/* DSA-in-C book: lexer and preprocessor of the in-browser C compiler.
   Plain JavaScript, no library. MIT License. */
(function (G) {
'use strict';
const CC = G.CC = G.CC || {};

class CError extends Error {
  constructor(msg, tok) { super(msg); this.file = tok && tok.file; this.line = tok && tok.line; this.col = tok && tok.col; }
}
CC.CError = CError;

const PUNCT = ['...', '<<=', '>>=', '->', '++', '--', '<<', '>>', '<=', '>=', '==', '!=', '&&', '||', '*=', '/=', '%=', '+=', '-=', '&=', '^=', '|=', '##',
  '[', ']', '(', ')', '{', '}', '.', '&', '*', '+', '-', '~', '!', '/', '%', '<', '>', '^', '|', '?', ':', ';', '=', ',', '#'];

/* Turns source text into tokens. Each token: k (id, num, str, chr, p), v, file, line, col, bol (first on its line), ws (space before). */
function lex(src, file) {
  const out = []; let i = 0, line = 1, ls = 0, bol = true, ws = false; const n = src.length;
  const tok = (k, v, s) => { out.push({ k, v, file, line, col: s - ls + 1, bol, ws }); bol = false; ws = false; };
  while (i < n) {
    const c = src[i];
    if (c === '\n') { line++; i++; ls = i; bol = true; ws = false; continue; }
    if (c === ' ' || c === '\t' || c === '\r' || c === '\f' || c === '\v') { i++; ws = true; continue; }
    if (c === '\\' && (src[i + 1] === '\n' || (src[i + 1] === '\r' && src[i + 2] === '\n'))) { i += src[i + 1] === '\r' ? 3 : 2; line++; ls = i; ws = true; continue; }
    if (c === '/' && src[i + 1] === '/') { while (i < n && src[i] !== '\n') { if (src[i] === '\\' && src[i + 1] === '\n') { i++; line++; } i++; } ws = true; continue; }
    if (c === '/' && src[i + 1] === '*') {
      const s = i; i += 2;
      while (i < n && !(src[i] === '*' && src[i + 1] === '/')) { if (src[i] === '\n') { line++; ls = i + 1; } i++; }
      if (i >= n) throw new CError('comment is not closed (missing */)', { file, line, col: s - ls + 1 });
      i += 2; ws = true; continue;
    }
    const s = i;
    if (/[A-Za-z_$]/.test(c)) {
      while (i < n && /[A-Za-z0-9_$]/.test(src[i])) i++;
      const w = src.slice(s, i);
      if ((w === 'L' || w === 'u' || w === 'U' || w === 'u8') && (src[i] === '"' || src[i] === "'")) { /* prefix: treat like plain */ }
      else { tok('id', w, s); continue; }
    }
    if (/[0-9]/.test(c) || (c === '.' && /[0-9]/.test(src[i + 1]))) {
      i++;
      while (i < n) {
        const d = src[i];
        if ((src[i + 1] === '+' || src[i + 1] === '-') && (/^0[xX]/.test(src.slice(s, i)) ? /[pP]/.test(d) : /[eE]/.test(d))) { i += 2; continue; }
        if (/[0-9A-Za-z_.]/.test(d)) { i++; continue; }
        break;
      }
      tok('num', src.slice(s, i), s); continue;
    }
    if (src[i] === '"' || src[i] === "'") {
      const q = src[i]; i++;
      while (i < n && src[i] !== q) { if (src[i] === '\\') i++; if (src[i] === '\n') throw new CError('string or character is not closed', { file, line, col: s - ls + 1 }); i++; }
      if (i >= n) throw new CError('string or character is not closed', { file, line, col: s - ls + 1 });
      i++;
      let raw = src.slice(s, i); if (raw[0] !== q) raw = raw.slice(raw.indexOf(q));
      tok(q === '"' ? 'str' : 'chr', raw, s); continue;
    }
    let p = null;
    for (const P of PUNCT) if (src.startsWith(P, i)) { p = P; break; }
    if (!p) throw new CError(`unexpected character '${c}'`, { file, line, col: s - ls + 1 });
    i += p.length; tok('p', p, s);
  }
  return out;
}
CC.lex = lex;

/* Decodes the body of a string or char literal into a list of byte values (UTF-8 for other characters). */
const enc = new TextEncoder();
function unescape(raw, t) {
  const s = raw.slice(1, -1), b = [];
  for (let i = 0; i < s.length; i++) {
    let c = s[i];
    if (c !== '\\') {
      const cp = s.codePointAt(i);
      if (cp < 128) b.push(cp); else { const ch = String.fromCodePoint(cp); for (const x of enc.encode(ch)) b.push(x); if (cp > 0xffff) i++; }
      continue;
    }
    c = s[++i];
    const E = { n: 10, t: 9, r: 13, '0': 0, a: 7, b: 8, f: 12, v: 11, '\\': 92, "'": 39, '"': 34, '?': 63, e: 27 };
    if (c === 'x') { let j = i + 1, v = 0; while (j < s.length && /[0-9a-fA-F]/.test(s[j])) v = v * 16 + parseInt(s[j++], 16); b.push(v & 255); i = j - 1; }
    else if (/[0-7]/.test(c)) { let j = i, v = 0; while (j < s.length && j < i + 3 && /[0-7]/.test(s[j])) v = v * 8 + +s[j++]; b.push(v & 255); i = j - 1; }
    else if (c in E) b.push(E[c]);
    else throw new CError(`unknown escape sequence '\\${c}'`, t);
  }
  return b;
}
CC.unescape = unescape;

/* ---------------- preprocessor ---------------- */
function norm(p) { const o = []; for (const x of p.split('/')) { if (x === '..') { if (o.length && o[o.length - 1] !== '..') o.pop(); else o.push('..'); } else if (x && x !== '.') o.push(x); } return o.join('/'); }
function stringify(toks) {
  let s = '';
  toks.forEach((t, i) => { if (i && t.ws) s += ' '; s += t.v; });
  return '"' + s.replace(/\\/g, '\\\\').replace(/"/g, '\\"') + '"';
}

/* opts.files: { 'name.h': text } for #include "name.h"; CC.HEADERS for <name.h>. Returns tokens without directives. */
function preprocess(src, file, opts) {
  const macros = new Map(), once = new Set(), out = [];
  const files = (opts && opts.files) || {};
  const def = (name, body) => macros.set(name, { fn: false, body: lex(body, '<built-in>') });
  def('__STDC__', '1'); def('__STDC_VERSION__', '201112L'); def('__GNUC__', '4'); def('__x86_64__', '1'); def('__linux__', '1');
  if (opts && opts.defines) for (const k in opts.defines) def(k, String(opts.defines[k]));
  let depth = 0;

  function expand(toks) {
    const res = [];
    for (let i = 0; i < toks.length; i++) {
      const t = toks[i];
      if (t.k !== 'id' || (t.hide && t.hide.has(t.v))) { res.push(t); continue; }
      if (t.v === '__LINE__') { res.push({ ...t, k: 'num', v: String(t.line) }); continue; }
      if (t.v === '__FILE__') { res.push({ ...t, k: 'str', v: JSON.stringify(t.file) }); continue; }
      const m = macros.get(t.v);
      if (!m) { res.push(t); continue; }
      const hide = new Set(t.hide || []); hide.add(t.v);
      if (!m.fn) {
        const body = m.body.map((b, j) => ({ ...b, file: t.file, line: t.line, col: t.col, hide, ws: j ? b.ws : t.ws }));
        for (const x of expand(paste(body))) res.push(x);
        continue;
      }
      if (!(toks[i + 1] && toks[i + 1].v === '(' && toks[i + 1].k === 'p')) { res.push(t); continue; }
      let j = i + 2, lvl = 0; const args = [[]];
      for (; j < toks.length; j++) {
        const a = toks[j];
        if (a.k === 'p' && a.v === '(') lvl++;
        else if (a.k === 'p' && a.v === ')') { if (!lvl) break; lvl--; }
        else if (a.k === 'p' && a.v === ',' && !lvl && !(m.va && args.length > m.params.length)) { args.push([]); continue; }
        args[args.length - 1].push(a);
      }
      if (j >= toks.length) throw new CError(`missing ')' in call of macro '${t.v}'`, t);
      if (m.params.length === 0 && args.length === 1 && !args[0].length) args.length = 0;
      const np = m.params.length + (m.va ? 1 : 0);
      if (m.va && args.length === m.params.length) args.push([]);
      if (args.length !== np) throw new CError(`macro '${t.v}' needs ${np} argument(s), got ${args.length}`, t);
      const body = [];
      for (let k = 0; k < m.body.length; k++) {
        const b = m.body[k];
        const pi = b.k === 'id' ? (b.v === '__VA_ARGS__' && m.va ? m.params.length : m.params.indexOf(b.v)) : -1;
        if (b.k === 'p' && b.v === '#' && m.body[k + 1] && m.body[k + 1].k === 'id') {
          const n2 = m.body[k + 1], q = n2.v === '__VA_ARGS__' ? m.params.length : m.params.indexOf(n2.v);
          if (q >= 0) { body.push({ k: 'str', v: stringify(args[q]), file: t.file, line: t.line, col: t.col, ws: b.ws }); k++; continue; }
        }
        if (pi >= 0) {
          const nearPaste = (m.body[k - 1] && m.body[k - 1].v === '##') || (m.body[k + 1] && m.body[k + 1].v === '##');
          const a = nearPaste ? args[pi] : expand(args[pi]);
          if (!a.length && nearPaste) body.push({ k: 'pm', v: '', file: t.file, line: t.line });
          a.forEach((x, z) => body.push({ ...x, ws: z ? x.ws : b.ws }));
          continue;
        }
        body.push({ ...b, file: t.file, line: t.line, col: t.col });
      }
      const sub = paste(body).filter(x => x.k !== 'pm').map((x, z) => ({ ...x, hide: new Set([...(x.hide || []), ...hide]), ws: z ? x.ws : t.ws }));
      for (const x of expand(sub)) res.push(x);
      i = j;
    }
    return res;
  }
  function paste(body) {
    const r = [];
    for (let k = 0; k < body.length; k++) {
      if (body[k].k === 'p' && body[k].v === '##' && r.length && body[k + 1]) {
        const a = r.pop(), b = body[++k];
        const txt = (a.v || '') + (b.v || '');
        if (!txt) { r.push({ ...a, k: 'pm', v: '' }); continue; }
        const lt = lex(txt, a.file);
        if (lt.length !== 1) throw new CError(`'##' made an invalid token '${txt}'`, a);
        r.push({ ...a, k: lt[0].k, v: lt[0].v });
      } else r.push(body[k]);
    }
    return r;
  }

  function evalIf(toks, at) {
    const t2 = [];
    for (let i = 0; i < toks.length; i++) {
      const t = toks[i];
      if (t.k === 'id' && t.v === 'defined') {
        let nm, par = toks[i + 1] && toks[i + 1].v === '(';
        nm = toks[i + (par ? 2 : 1)]; if (!nm) throw new CError('defined needs a name', t);
        t2.push({ ...t, k: 'num', v: macros.has(nm.v) ? '1' : '0' }); i += par ? 3 : 1;
      } else t2.push(t);
    }
    const e = expand(t2).map(t => t.k === 'id' ? { ...t, k: 'num', v: '0' } : t);
    let p = 0;
    const peek = () => e[p] && e[p].v, nx = () => e[p++];
    function prim() {
      const t = nx(); if (!t) throw new CError('#if: expression ends too early', at);
      if (t.v === '(') { const v = cond(); if (nx()?.v !== ')') throw new CError("#if: missing ')'", at); return v; }
      if (t.v === '!') return prim() ? 0n : 1n; if (t.v === '-') return -prim(); if (t.v === '+') return prim(); if (t.v === '~') return ~prim();
      if (t.k === 'num') return BigInt(t.v.replace(/[uUlL]+$/, '').replace(/^0([0-7]+)$/, '0o$1'));
      if (t.k === 'chr') return BigInt(unescape(t.v, t)[0] || 0);
      throw new CError(`#if: unexpected '${t.v}'`, t);
    }
    const B = [['||'], ['&&'], ['|'], ['^'], ['&'], ['==', '!='], ['<', '>', '<=', '>='], ['<<', '>>'], ['+', '-'], ['*', '/', '%']];
    function bin(l) {
      if (l >= B.length) return prim();
      let a = bin(l + 1);
      while (B[l].includes(peek())) {
        const op = nx().v, b = bin(l + 1);
        a = op === '||' ? BigInt(!!a || !!b) : op === '&&' ? BigInt(!!a && !!b) : op === '|' ? a | b : op === '^' ? a ^ b : op === '&' ? a & b : op === '==' ? BigInt(a === b) : op === '!=' ? BigInt(a !== b)
          : op === '<' ? BigInt(a < b) : op === '>' ? BigInt(a > b) : op === '<=' ? BigInt(a <= b) : op === '>=' ? BigInt(a >= b) : op === '<<' ? a << b : op === '>>' ? a >> b
          : op === '+' ? a + b : op === '-' ? a - b : op === '*' ? a * b : (b === 0n ? (() => { throw new CError('#if: division by zero', at); })() : op === '/' ? a / b : a % b);
      }
      return a;
    }
    function cond() { const c = bin(0); if (peek() === '?') { nx(); const a = cond(); if (nx()?.v !== ':') throw new CError("#if: missing ':'", at); const b = cond(); return c ? a : b; } return c; }
    const v = cond(); if (p < e.length) throw new CError(`#if: unexpected '${e[p].v}'`, e[p]);
    return v !== 0n;
  }

  function run(src, file) {
    if (++depth > 50) throw new CError('#include nested too deep', { file, line: 1 });
    const toks = lex(src, file), conds = [];
    let text = [];
    const active = () => conds.every(c => c.on);
    const flush = () => { if (text.length) { for (const t of expand(text)) out.push(t); text = []; } };
    for (let i = 0; i < toks.length;) {
      const t = toks[i];
      if (t.bol && t.k === 'p' && t.v === '#') {
        const line = []; i++;
        while (i < toks.length && !toks[i].bol) line.push(toks[i++]);
        const d = line[0] ? line[0].v : '', rest = line.slice(1);
        if (d === 'ifdef' || d === 'ifndef') { const on = active() && (macros.has(rest[0] && rest[0].v) === (d === 'ifdef')); conds.push({ on, done: on, parent: active() }); continue; }
        if (d === 'if') { const par = active(); const on = par && evalIf(rest, t); conds.push({ on, done: on, parent: par }); continue; }
        if (d === 'elif') { const c = conds[conds.length - 1]; if (!c) throw new CError('#elif without #if', t); if (c.done || !c.parent) c.on = false; else { c.on = evalIf(rest, t); c.done = c.on; } continue; }
        if (d === 'else') { const c = conds[conds.length - 1]; if (!c) throw new CError('#else without #if', t); c.on = c.parent && !c.done; c.done = true; continue; }
        if (d === 'endif') { if (!conds.pop()) throw new CError('#endif without #if', t); continue; }
        if (!active()) continue;
        flush();
        if (d === 'define') {
          const nm = rest[0]; if (!nm || nm.k !== 'id') throw new CError('#define needs a name', t);
          if (rest[1] && rest[1].v === '(' && !rest[1].ws) {
            const params = []; let k = 2, va = false;
            for (; k < rest.length && rest[k].v !== ')'; k++) { if (rest[k].v === ',') continue; if (rest[k].v === '...') va = true; else params.push(rest[k].v); }
            macros.set(nm.v, { fn: true, params, va, body: rest.slice(k + 1) });
          } else macros.set(nm.v, { fn: false, body: rest.slice(1) });
        } else if (d === 'undef') macros.delete(rest[0] && rest[0].v);
        else if (d === 'include') {
          let nm, sys;
          if (rest[0] && rest[0].k === 'str') { nm = rest[0].v.slice(1, -1); sys = false; }
          else if (rest[0] && rest[0].v === '<') { nm = rest.slice(1, rest.findIndex(x => x.v === '>')).map(x => x.v).join(''); sys = true; }
          else throw new CError('#include needs "file" or <file>', t);
          const rel = norm((file.includes('/') ? file.slice(0, file.lastIndexOf('/') + 1) : '') + nm), base = nm.split('/').pop();
          const key = files[rel] != null ? rel : files[base] != null ? base : null;
          if (!sys && key) { if (!once.has(key)) run(files[key], key); }
          else if (CC.HEADERS[nm] != null) { if (!once.has('<' + nm + '>')) { once.add('<' + nm + '>'); run(CC.HEADERS[nm], nm); } }
          else throw new CError(sys ? `<${nm}> is not supported in the browser compiler` : `cannot find "${nm}"`, t);
        } else if (d === 'pragma') { if (rest[0] && rest[0].v === 'once') once.add(file); }
        else if (d === 'error') throw new CError('#error ' + rest.map(x => x.v).join(' '), t);
        else if (d === 'warning' || d === 'line' || d === '') { }
        else throw new CError(`unknown directive #${d}`, t);
        continue;
      }
      if (active()) text.push(t);
      i++;
    }
    flush();
    if (conds.length) throw new CError('#if without #endif', { file, line: toks.length ? toks[toks.length - 1].line : 1 });
    depth--;
  }
  run(src, file);
  return out;
}
CC.preprocess = preprocess;
})(globalThis);
