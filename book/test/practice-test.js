/* Checks the Submit feature on every solution: the solution itself must pass its own checks and give gcc's output,
   and the starter (with the TODOs) must compile. Needs book/test/expected.json (node book/test/expected.js).
   Usage: node book/test/practice-test.js [filter]     MIT License. */
'use strict';
const fs = require('fs'), path = require('path'), os = require('os');
const { Worker, isMainThread, parentPort } = require('worker_threads');
const ROOT = path.join(__dirname, '..', '..'), EN = path.join(ROOT, 'en');
const P = require('../site/practice.js');
if (!isMainThread) {
  for (const f of ['pp.js', 'headers.js', 'parse.js', 'gen.js', 'rt.js']) (0, eval)(fs.readFileSync(path.join(__dirname, '..', 'cc', f), 'utf8'));
  parentPort.on('message', ({ file, rel }) => {
    const ph = path.dirname(path.dirname(file)), files = {};
    for (const sub of fs.readdirSync(ph)) { const d = path.join(ph, sub); if (fs.statSync(d).isDirectory()) for (const h of fs.readdirSync(d)) if (h.endsWith('.h')) files[sub + '/' + h] = fs.readFileSync(path.join(d, h), 'utf8'); }
    const sol = fs.readFileSync(file, 'utf8'), vf = 'solutions/' + path.basename(file);
    const r = { kind: P.kind(sol) };
    try {
      const prog = CC.compile(P.check(sol, sol), { file: vf, files });
      const o = [], e = [];
      const res = CC.run(prog, { env: { QUICK: '1' }, onWrite: (fd, b) => (fd === 1 ? o : e).push(Buffer.from(b)) });
      Object.assign(r, { code: res.code, trap: res.trap, out: Buffer.concat(o).toString('utf8'), chk: P.result(Buffer.concat(e).toString('utf8')) });
    } catch (err) { r.err = 'check: ' + err.message + (err.line ? ' line ' + err.line : ''); }
    try {
      const st = P.starter(sol, { todo: 'TODO', mine: 'mine' });
      CC.compile(st, { file: vf, files });
      if (process.env.STARTER) {   /* an empty starter must not pass */
        let o = '', e = ''; const res = CC.run(CC.compile(P.check(st, sol), { file: vf, files }), { env: { QUICK: '1' }, maxOut: 1 << 20, onWrite: (fd, b) => { const s = Buffer.from(b).toString('latin1'); if (fd === 1) o += s; else e += s; } });
        const c = P.result(e); r.spass = !res.trap && res.code === 0 && !c.bad && (c.end || r.kind === 'prog') && o === r.out;
      }
    } catch (err) { r.serr = 'starter: ' + err.message + (err.line ? ' line ' + err.line : ''); }
    parentPort.postMessage(r);
  });
  return;
}
const EXP = JSON.parse(fs.readFileSync(path.join(__dirname, 'expected.json'), 'utf8')), filt = process.argv[2] || '';
const jobs = [];
for (const ph of fs.readdirSync(EN).filter(d => d.startsWith('phase-')).sort()) {
  const d = path.join(EN, ph, 'solutions'); if (!fs.existsSync(d)) continue;
  for (const f of fs.readdirSync(d).filter(f => f.endsWith('.c')).sort()) { const rel = `${ph}/solutions/${f}`; if (rel.includes(filt)) jobs.push({ file: path.join(d, f), rel }); }
}
let next = 0, done = 0, bad = 0; const stat = { fn: 0, prog: 0, checks: 0 };
const T = +(process.env.CC_TIMEOUT || 120) * 1000;
function worker() {
  const w = new Worker(__filename, { resourceLimits: { stackSizeMb: 256, maxOldGenerationSizeMb: 4096 } });
  const one = () => {
    if (next >= jobs.length) { w.terminate(); return; }
    const j = jobs[next++];
    const t = setTimeout(() => { w.terminate(); end(j, { err: 'timeout' }); worker(); }, T);
    w.once('message', r => { clearTimeout(t); end(j, r); one(); });
    w.postMessage(j);
  };
  one();
}
function end(j, r) {
  const e = EXP[j.rel], why = [];
  if (r.err) why.push(r.err);
  else {
    if (r.code !== 0 || r.trap) why.push(`exit ${r.code} ${r.trap || ''}`);
    if (r.kind === 'fn' && (r.chk.bad || !r.chk.end)) why.push(`checks ok ${r.chk.ok} bad ${r.chk.bad} end ${r.chk.end} ${r.chk.first || ''}`);
    if (e && r.out !== e.out) why.push('output differs from gcc');
    stat[r.kind]++; stat.checks += r.chk.ok;
  }
  if (r.serr) why.push(r.serr);
  if (r.spass) console.log('NOTE starter already passes', j.rel);
  if (why.length) { bad++; console.log('FAIL', j.rel, why.join('; ')); }
  if (++done === jobs.length) { console.log(`${jobs.length - bad} of ${jobs.length} solutions pass their own Submit check (${stat.fn} check your functions with ${stat.checks} checks, ${stat.prog} compare the whole program's output)`); process.exit(bad ? 1 : 0); }
}
for (let k = 0; k < Math.min(os.cpus().length, 8); k++) worker();
