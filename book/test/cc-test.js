/* Runs every course program with gcc and with the book's own C compiler, and compares the output.
   Usage: node book/test/cc-test.js [lang=en] [filter]     MIT License. */
'use strict';
const fs = require('fs'), path = require('path'), os = require('os'), { execFileSync, spawnSync } = require('child_process');
const { Worker, isMainThread, parentPort, workerData } = require('worker_threads');
const ROOT = path.join(__dirname, '..', '..');
const CCDIR = path.join(__dirname, '..', 'cc');
const load = () => { for (const f of ['pp.js', 'headers.js', 'parse.js', 'gen.js', 'rt.js']) (0, eval)(fs.readFileSync(path.join(CCDIR, f), 'utf8')); };

if (!isMainThread) {
  load();
  parentPort.on('message', ({ file }) => {
    const ph = path.dirname(path.dirname(file)), files = {};
    for (const sub of fs.readdirSync(ph)) { const d = path.join(ph, sub); if (fs.statSync(d).isDirectory()) for (const h of fs.readdirSync(d)) if (h.endsWith('.h')) files[sub + '/' + h] = fs.readFileSync(path.join(d, h), 'utf8'); }
    const vfile = path.basename(path.dirname(file)) + '/' + path.basename(file);
    const t0 = Date.now(); let r;
    try {
      const prog = CC.compile(fs.readFileSync(file, 'utf8'), { file: vfile, files });
      const t1 = Date.now();
      const out = [];
      const res = CC.run(prog, { env: { QUICK: '1' }, onWrite: (fd, b) => { if (fd === 1) out.push(Buffer.from(b)); }, prog: './' + path.basename(file, '.c') });
      r = { ok: true, code: res.code, trap: res.trap, out: Buffer.concat(out).toString('latin1'), ms: Date.now() - t0, cms: t1 - t0, leaks: res.leaks };
    } catch (e) { r = { ok: false, err: (e.file ? `${e.file}:${e.line}:${e.col}: ` : '') + e.message, ms: Date.now() - t0 }; }
    parentPort.postMessage(r);
  });
  return;
}

const lang = process.argv[2] || 'en', filt = process.argv[3] || '';
const files = [];
for (const ph of fs.readdirSync(path.join(ROOT, lang)).filter(d => d.startsWith('phase-')).sort())
  for (const sub of ['examples', 'solutions']) {
    const d = path.join(ROOT, lang, ph, sub); if (!fs.existsSync(d)) continue;
    for (const f of fs.readdirSync(d).sort()) if (f.endsWith('.c') && (ph + '/' + sub + '/' + f).includes(filt)) files.push(path.join(d, f));
  }
const tmp = fs.mkdtempSync(path.join(os.tmpdir(), 'cctest-'));
const TIMEOUT = +(process.env.CC_TIMEOUT || 60) * 1000;
/* output that depends on the clock or on addresses is compared only by exit code */
function gccRun(file) {
  const bin = path.join(tmp, path.basename(file, '.c'));
  execFileSync('gcc', ['-std=c11', '-g', '-w', file, '-o', bin, '-lm']);
  const a = spawnSync(bin, [], { env: { ...process.env, QUICK: '1' }, input: '', timeout: 60000 });
  const b = spawnSync(bin, [], { env: { ...process.env, QUICK: '1' }, input: '', timeout: 60000 });
  const src = fs.readFileSync(file, 'utf8');
  return { out: a.stdout.toString('latin1'), code: a.status, det: a.stdout.equals(b.stdout) && !/\btime\s*\(|\bclock\s*\(|%p/.test(src) };
}
const results = []; let next = 0, done = 0;
const N = Math.max(1, Math.min(os.cpus().length, 8));
function startWorker() {
  if (next >= files.length) return;
  const w = new Worker(__filename, { resourceLimits: { stackSizeMb: 256, maxOldGenerationSizeMb: 4096 } });
  const runOne = () => {
    if (next >= files.length) { w.terminate(); return; }
    const file = files[next++];
    const g = gccRun(file);
    const timer = setTimeout(() => { w.terminate(); finish(file, g, { ok: true, timeout: true, ms: TIMEOUT }); startWorker(); }, TIMEOUT);
    w.once('message', r => { clearTimeout(timer); finish(file, g, r); runOne(); });
    w.postMessage({ file });
  };
  w.on('error', e => { console.error('worker error', e); });
  runOne();
}
function finish(file, g, r) {
  const rel = path.relative(path.join(ROOT, lang), file);
  let st;
  if (!r.ok) st = 'COMPILE-ERROR';
  else if (r.timeout) st = 'TIMEOUT';
  else if (r.code !== g.code) st = 'EXIT-DIFF';
  else if (g.det && r.out !== g.out) st = 'OUTPUT-DIFF';
  else st = g.det ? 'PASS' : 'PASS-EXIT';
  results.push({ rel, st, r, g });
  done++;
  if (st !== 'PASS' && st !== 'PASS-EXIT') {
    let why = r.err || r.trap || '';
    if (st === 'OUTPUT-DIFF') { const a = r.out.split('\n'), b = g.out.split('\n'); const i = a.findIndex((x, k) => x !== b[k]); why = `line ${i + 1}: got ${JSON.stringify(a[i])} want ${JSON.stringify(b[i])}`; }
    if (st === 'EXIT-DIFF') why = `exit ${r.code} want ${g.code} ${r.trap || ''}`;
    console.log(`${st.padEnd(13)} ${rel}  ${why}`);
  }
  if (done === files.length) report();
}
function report() {
  const c = {}; for (const x of results) c[x.st] = (c[x.st] || 0) + 1;
  results.sort((a, b) => b.r.ms - a.r.ms);
  console.log('\nslowest:'); for (const x of results.slice(0, 8)) console.log(`  ${x.r.ms} ms  ${x.rel}`);
  console.log('\n' + Object.entries(c).map(([k, v]) => `${k}: ${v}`).join('   ') + `   (of ${files.length})`);
  let gcc = ''; try { gcc = execFileSync('gcc', ['--version']).toString().split('\n')[0]; } catch (e) { }
  results.sort((a, b) => a.rel < b.rel ? -1 : 1);
  const rep = { gcc, node: process.version, date: new Date().toISOString().slice(0, 10), lang, results: results.map(x => ({ file: x.rel, status: x.st, ms: x.r.ms, error: x.r.err || x.r.trap || null })) };
  if (process.env.CC_RESULTS) fs.writeFileSync(process.env.CC_RESULTS, JSON.stringify(rep));
  process.exitCode = results.some(x => !x.st.startsWith('PASS')) ? 1 : 0;
}
for (let i = 0; i < N; i++) startWorker();
