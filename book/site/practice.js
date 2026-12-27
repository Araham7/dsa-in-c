/* DSA-in-C book: practice mode for the problems. MIT License.
   From a tested solution it makes
   - a starter: the same file, with the body of each function to write replaced by a TODO, and a small main of your own;
   - a check: your functions + the solution's own main, whose assert() lines become counted checks that keep going.
   Your program's output is then compared with the output gcc gave for the solution (made by book/test/expected.js). */
'use strict';
const Practice = (() => {
  /* helpers that only print, build or check test data stay as they are */
  const KEEP = /^(print|show|dump|check|verify|is_sorted|brute|naive|slow_|ref_|test|fill|make_|build_|random|rnd|rand|xrand|lcg|cmp|compare|free_|destroy|list_from|from_array|to_array|arr_eq|same_|eq_)/i;

  /* top-level functions before main: [{ name, ret, start, open, end }] (open = index of '{', end = after '}') */
  function scan(src) {
    const out = []; let i = 0, depth = 0, seg = 0;
    const n = src.length;
    while (i < n) {
      const c = src[i], d = src[i + 1];
      if (c === '/' && d === '/') { i = src.indexOf('\n', i); if (i < 0) break; continue; }
      if (c === '/' && d === '*') { i = src.indexOf('*/', i + 2); if (i < 0) break; i += 2; continue; }
      if (c === '"' || c === "'") { i++; while (i < n && src[i] !== c) { if (src[i] === '\\') i++; i++; } i++; continue; }
      if (c === '#' && depth === 0 && /(^|\n)[ \t]*$/.test(src.slice(Math.max(0, i - 80), i))) {   /* preprocessor line, with \ continuations */
        while (i < n && !(src[i] === '\n' && src[i - 1] !== '\\')) i++;
        seg = i; continue;
      }
      if (c === '{') {
        if (depth === 0) {
          const head = strip(src.slice(seg, i));
          const m = head.match(/([A-Za-z_]\w*)\s*\(((?:[^()]|\([^()]*\))*)\)\s*$/);
          if (m && !/=\s*$/.test(head) && !/^\s*(struct|union|enum|typedef)\b[^(]*$/.test(head.slice(0, m.index))) {
            const ret = head.slice(0, m.index).replace(/\b(static|inline|extern)\b/g, '').trim();
            out.push({ name: m[1], ret, start: seg, open: i });
            depth++; i++; out[out.length - 1].pending = true; continue;
          }
        }
        depth++;
      } else if (c === '}') {
        depth--;
        if (depth === 0) { const f = out[out.length - 1]; if (f && f.pending) { f.end = i + 1; delete f.pending; } seg = i + 1; }
      } else if (c === ';' && depth === 0) seg = i + 1;
      i++;
    }
    return out.filter(f => f.end);
  }
  function strip(s) { return s.replace(/\/\*[\s\S]*?\*\//g, ' ').replace(/\/\/[^\n]*/g, ' ').trim(); }
  const MAIN = /^int\s+main\s*\(\s*(void)?\s*\)/m;
  /* everything before main, and main itself */
  function split(src) { const m = MAIN.exec(src); return m ? [src.slice(0, m.index), src.slice(m.index)] : [src, '']; }

  function stub(f, words) {
    const todo = `    /* ${words.todo} */\n`;
    if (/^void$/.test(f.ret)) return '{\n' + todo + '}';
    return '{\n' + todo + `    ${f.ret} dsa_r = {0};\n    return dsa_r;\n}`;
  }
  /* words: { todo, mine } in the reader's language */
  function starter(sol, words) {
    const [pre] = split(sol);
    const fns = scan(pre).filter(f => f.name !== 'main' && !KEEP.test(f.name));
    let s = pre;
    for (const f of fns.reverse()) s = s.slice(0, f.open) + stub(f, words) + s.slice(f.end);
    return s.replace(/\s*$/, '\n\n') + `int main(void)\n{\n    /* ${words.mine} */\n    return 0;\n}\n`;
  }
  /* has the solution functions for you to write? (otherwise the whole program is yours, and only its output is compared) */
  function kind(sol) { const [pre] = split(sol); return scan(pre).some(f => f.name !== 'main' && !KEEP.test(f.name)) ? 'fn' : 'prog'; }

  /* your code + the solution's main as a check */
  function check(mine, sol) {
    if (kind(sol) === 'prog') return mine;
    const [, hidden] = split(sol);
    const [yours] = split(mine);
    const inc = (sol.match(/^[ \t]*#[ \t]*include[^\n]*$/gm) || []).join('\n');
    const body = hidden.replace(MAIN, 'static int dsa_chk_main(void)').replace(/\bassert\s*\(/g, 'DSA_CHECK(');
    return inc + '\n#include <stdio.h>\n' + yours +
      '\nstatic unsigned long dsa_chk_ok, dsa_chk_bad;\nstatic void dsa_chk_fail(const char *e) { if (dsa_chk_bad++ < 3) fprintf(stderr, "\\n@@FAIL %s\\n", e); }\n' +
      '#define DSA_CHECK(e) ((e) ? (void)dsa_chk_ok++ : dsa_chk_fail(#e))\n' +
      body + '\nint main(void)\n{\n    int r = dsa_chk_main();\n    fprintf(stderr, "\\n@@END %lu %lu\\n", dsa_chk_ok, dsa_chk_bad);\n    return r;\n}\n';
  }
  /* reads the check lines from what the program wrote to stderr */
  function result(err) {
    let ok = 0, bad = 0, first = null, end = false; const rest = [];
    for (const ln of err.split('\n')) {
      if (ln.startsWith('@@FAIL ')) { bad++; if (!first) first = ln.slice(7); }
      else if (ln.startsWith('@@END ')) { const m = ln.split(' '); ok = +m[1]; bad = +m[2]; end = true; }
      else rest.push(ln);
    }
    return { ok, bad, first, end, err: rest.join('\n').replace(/^\n+|\n+$/g, '') };
  }
  /* functions of yours that are still the empty starter */
  function todo(mine) {
    const [pre] = split(mine);
    return scan(pre).filter(f => /^\{\s*\/\*[\s\S]*?\*\/\s*(?:[^;{}]*\bdsa_r = \{0\};\s*return dsa_r;\s*)?\}$/.test(pre.slice(f.open, f.end))).map(f => f.name);
  }
  return { starter, check, result, kind, todo, scan, split };
})();
if (typeof module !== 'undefined') module.exports = Practice;
