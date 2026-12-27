/* Runs every solution of the course with gcc (QUICK=1, twice) and keeps its output, for the Submit check of the book.
   Output that changes between runs (clock, addresses, random seeds from time) is left out: those are checked by their asserts only.
   Usage: node book/test/expected.js  ->  book/test/expected.json     MIT License. */
'use strict';
const fs = require('fs'), path = require('path'), os = require('os'), { execFileSync, spawnSync } = require('child_process');
const ROOT = path.join(__dirname, '..', '..'), EN = path.join(ROOT, 'en');
const tmp = fs.mkdtempSync(path.join(os.tmpdir(), 'expected-'));
const out = {}; let n = 0, kept = 0;
for (const ph of fs.readdirSync(EN).filter(d => d.startsWith('phase-')).sort()) {
  const d = path.join(EN, ph, 'solutions'); if (!fs.existsSync(d)) continue;
  for (const f of fs.readdirSync(d).filter(f => f.endsWith('.c')).sort()) {
    const file = path.join(d, f), bin = path.join(tmp, f.slice(0, -2)), src = fs.readFileSync(file, 'utf8'); n++;
    try { execFileSync('gcc', ['-std=c11', '-g', '-w', file, '-o', bin, '-lm']); } catch (e) { console.log('gcc failed', ph, f); continue; }
    const run = () => spawnSync(bin, [], { env: { ...process.env, QUICK: '1' }, input: '', timeout: 60000 });
    const a = run(), b = run();
    if (!a.stdout.equals(b.stdout) || /\btime\s*\(|\bclock\s*\(|%p/.test(src)) continue;
    out[`${ph}/solutions/${f}`] = { out: a.stdout.toString('utf8'), code: a.status };
    kept++;
  }
}
fs.writeFileSync(path.join(__dirname, 'expected.json'), JSON.stringify(out));
console.log(`expected output of ${kept} of ${n} solutions`);
