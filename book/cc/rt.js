/* DSA-in-C book: runtime of the in-browser C compiler: memory, malloc, printf, scanf, strings, math.
   Plain JavaScript, no library. MIT License. */
(function (G) {
'use strict';
const CC = G.CC = G.CC || {};

class Exit { constructor(code) { this.code = code; } }
class Trap { constructor(msg, code) { this.msg = msg; this.code = code; } }
CC.Exit = Exit; CC.Trap = Trap;

const STACK = 8 << 20, MB = 1 << 20;
const te = new TextEncoder();

function run(prog, opts) {
  opts = opts || {};
  const env = opts.env || {};
  const stdinBytes = typeof opts.stdin === 'string' ? te.encode(opts.stdin) : (opts.stdin || new Uint8Array(0));
  const maxOut = opts.maxOut || (8 * MB);
  /* ---------- memory ---------- */
  const SP0 = Math.ceil((prog.dataEnd + 64) / 16) * 16, SL = SP0 + STACK, HEAP0 = SL + 64;
  let buf, cap = 0;
  const want = HEAP0 + 16 * MB;
  for (const max of [2048 * MB, 1024 * MB, 512 * MB]) {
    try { buf = new ArrayBuffer(want, { maxByteLength: max }); if (buf.resizable) { cap = max; break; } } catch (e) { }
  }
  if (!cap) { buf = new ArrayBuffer(256 * MB); cap = 256 * MB; }
  const M = { I8: new Int8Array(buf), U8: new Uint8Array(buf), I16: new Int16Array(buf), U16: new Uint16Array(buf), I32: new Int32Array(buf), U32: new Uint32Array(buf),
    B64: new BigInt64Array(buf), BU64: new BigUint64Array(buf), F32: new Float32Array(buf), F64: new Float64Array(buf) };
  const { I8, U8, I16, U16, I32, U32, B64, BU64, F32, F64 } = M;
  const DV = new DataView(buf);
  U8.set(prog.data, prog.dataBase);
  function grow(need) {
    if (need <= buf.byteLength) return true;
    if (!buf.resizable || need > cap) return false;
    let n = buf.byteLength; while (n < need) n = Math.min(cap, n * 2);
    buf.resize(n); return true;
  }

  /* ---------- output ---------- */
  let outN = 0; const outChunks = [];
  function write(fd, bytes) {
    outN += bytes.length;
    if (outN > maxOut) { const msg = te.encode('\n[output stopped: more than ' + (maxOut / MB) + ' MB]\n'); outChunks.push([2, msg]); if (opts.onWrite) opts.onWrite(2, msg); throw new Trap('output limit reached', 1); }
    if (opts.onWrite) opts.onWrite(fd, bytes); else outChunks.push([fd, bytes]);
  }
  const wstr = (fd, s) => write(fd, te.encode(s));

  /* ---------- traps and helpers ---------- */
  const H = {
    $di: (a, b) => { if (b === 0) throw new Trap('Floating point exception: integer division by zero', 136); return (a / b) | 0; },
    $mi: (a, b) => { if (b === 0) throw new Trap('Floating point exception: integer division by zero (%)', 136); return (a % b) | 0; },
    $du: (a, b) => { if (b === 0) throw new Trap('Floating point exception: integer division by zero', 136); return Math.floor(a / b) >>> 0; },
    $mu: (a, b) => { if (b === 0) throw new Trap('Floating point exception: integer division by zero (%)', 136); return a % b; },
    $dl: (a, b) => { if (b === 0n) throw new Trap('Floating point exception: integer division by zero', 136); return BigInt.asIntN(64, a / b); },
    $ml: (a, b) => { if (b === 0n) throw new Trap('Floating point exception: integer division by zero (%)', 136); return a % b; },
    $d2b: CC.H.$d2b,
    $cpy: (d, s, n) => {
      if (d === s) return d;
      if (n <= 256 && !((d | s | n) & 3)) { const a = d >> 2, b = s >> 2, m = n >> 2; if (a < b || a >= b + m) for (let i = 0; i < m; i++) U32[a + i] = U32[b + i]; else for (let i = m - 1; i >= 0; i--) U32[a + i] = U32[b + i]; return d; }
      U8.copyWithin(d, s, s + n); return d;
    },
    $zero: (a, n) => { U8.fill(0, a, a + n); },
    $so: () => { throw new Trap('Stack overflow (recursion too deep)', 139); },
    $bad: m => { throw new Trap(m, 139); },
    $ld128: (a, u) => { const v = (BU64[(a >> 3) + 1] << 64n) | BU64[a >> 3]; return u ? v : BigInt.asIntN(128, v); },
    $st128: (a, v) => { const w = BigInt.asUintN(128, v); BU64[a >> 3] = w & 0xffffffffffffffffn; BU64[(a >> 3) + 1] = w >> 64n; return v; },
    $__ovf: (op, a, b, p, sz, u) => {
      const ex = op === 'm' ? a * b : op === 'a' ? a + b : a - b;
      const v = u ? BigInt.asUintN(sz * 8, ex) : BigInt.asIntN(sz * 8, ex);
      storeInt(p, sz, v); return v === ex ? 0 : 1;
    },
  };
  function storeInt(p, sz, v) {
    if (sz === 8) DV.setBigUint64(p, BigInt.asUintN(64, v), true);
    else if (sz === 4) DV.setUint32(p, Number(BigInt.asUintN(32, v)), true);
    else if (sz === 2) DV.setUint16(p, Number(BigInt.asUintN(16, v)), true);
    else U8[p] = Number(BigInt.asUintN(8, v));
  }

  /* ---------- malloc ---------- */
  let brk = HEAP0;
  const freeSmall = [], freeBig = new Map();
  let liveN = 0, liveB = 0;
  const A = 0xA110C8ED >>> 0, FR = 0xF7EEB10C >>> 0;
  function malloc(n) {
    n = Number(n); if (n < 0 || n > cap) return 0;
    const sz = Math.max(16, Math.ceil(n / 16) * 16);
    let p = 0;
    if (sz <= 4096) { const l = freeSmall[sz >> 4]; if (l && l.length) p = l.pop(); }
    else { const l = freeBig.get(sz); if (l && l.length) p = l.pop(); }
    if (!p) {
      if (!grow(brk + sz + 16)) return 0;
      p = brk + 16; brk += sz + 16;
      U32[(p - 8) >> 2] = sz;
    }
    U32[(p - 4) >> 2] = A; U32[(p - 12) >> 2] = n;
    liveN++; liveB += n;
    return p;
  }
  function blockOk(p, what) {
    if (p < HEAP0 + 16 || p >= brk || (p & 15)) throw new Trap(`${what}(): invalid pointer (not from malloc)`, 134);
    const m = U32[(p - 4) >> 2];
    if (m === FR) throw new Trap(`${what}(): double free detected (this memory was already freed)`, 134);
    if (m !== A) throw new Trap(`${what}(): invalid pointer (not from malloc, or memory before it was overwritten)`, 134);
  }
  function free(p) {
    if (!p) return;
    blockOk(p, 'free');
    const sz = U32[(p - 8) >> 2];
    U32[(p - 4) >> 2] = FR; liveN--; liveB -= U32[(p - 12) >> 2];
    if (sz <= 4096) (freeSmall[sz >> 4] || (freeSmall[sz >> 4] = [])).push(p);
    else { let l = freeBig.get(sz); if (!l) freeBig.set(sz, l = []); l.push(p); }
  }
  function realloc(p, n) {
    if (!p) return malloc(n);
    blockOk(p, 'realloc');
    n = Number(n);
    if (n === 0) { free(p); return 0; }
    const sz = U32[(p - 8) >> 2], old = U32[(p - 12) >> 2];
    if (n <= sz) { U32[(p - 12) >> 2] = n; liveB += n - old; return p; }
    const q = malloc(n); if (!q) return 0;
    U8.copyWithin(q, p, p + old); free(p); return q;
  }
  function calloc(a, b) { const n = Number(a) * Number(b); const p = malloc(n); if (p) U8.fill(0, p, p + n); return p; }

  /* ---------- strings ---------- */
  const slen = p => { let q = p; while (U8[q]) q++; return q - p; };
  const sbytes = p => U8.subarray(p, p + slen(p));
  const sjs = p => new TextDecoder().decode(sbytes(p));
  function cstr(s) { const b = te.encode(s); const p = malloc(b.length + 1); U8.set(b, p); U8[p + b.length] = 0; return p; }

  /* ---------- printf ---------- */
  function toBig(v) { return typeof v === 'bigint' ? v : BigInt(Math.trunc(Number(v) || 0)); }
  function roundScaled(x, k) {   /* round-half-even of |x| * 10^k, exact; x finite double */
    DV.setFloat64(0, x, true); /* scratch at address 0 (the null guard page) */
    const hi = DV.getUint32(4, true), lo = DV.getUint32(0, true);
    const ex = (hi >>> 20) & 0x7ff; let m = (BigInt(hi & 0xfffff) << 32n) | BigInt(lo), e;
    if (ex === 0) e = -1074; else { m |= 1n << 52n; e = ex - 1075; }
    let num = m, den = 1n;
    if (e >= 0) num <<= BigInt(e); else den <<= BigInt(-e);
    if (k >= 0) num *= 10n ** BigInt(k); else den *= 10n ** BigInt(-k);
    let q = num / den; const r = num - q * den;
    if (2n * r > den || (2n * r === den && (q & 1n))) q++;
    DV.setFloat64(0, 0, true);
    return q;
  }
  function fmtF(x, prec) { const q = roundScaled(x, prec).toString(); if (!prec) return q; const s = q.padStart(prec + 1, '0'); return s.slice(0, -prec) + '.' + s.slice(-prec); }
  function fmtE(x, prec, up) {
    let X;
    if (x === 0) X = 0;
    else {
      X = Math.floor(Math.log10(x));
      for (let it = 0; it < 4; it++) {
        const q = roundScaled(x, prec - X), lim = 10n ** BigInt(prec);
        if (q >= lim * 10n) X++; else if (q < lim) X--; else break;
      }
    }
    const q = x === 0 ? '0'.repeat(prec + 1) : roundScaled(x, prec - X).toString();
    const ds = q.slice(0, 1) + (prec ? '.' + q.slice(1) : '');
    return [ds + (up ? 'E' : 'e') + (X < 0 ? '-' : '+') + String(Math.abs(X)).padStart(2, '0'), X];
  }
  function fmtFloat(v, c, prec, flags) {
    const up = c === 'F' || c === 'E' || c === 'G' || c === 'A';
    let neg = v < 0 || Object.is(v, -0); if (v !== v) { DV.setFloat64(0, v, true); neg = !!(DV.getUint32(4, true) >>> 31); DV.setFloat64(0, 0, true); }
    let x = Math.abs(v), body;
    if (x !== x) body = up ? 'NAN' : 'nan';
    else if (x === Infinity) body = up ? 'INF' : 'inf';
    else if (c === 'f' || c === 'F') body = fmtF(x, prec < 0 ? 6 : prec);
    else if (c === 'e' || c === 'E') body = fmtE(x, prec < 0 ? 6 : prec, up)[0];
    else if (c === 'g' || c === 'G') {
      let P = prec < 0 ? 6 : prec || 1;
      const [es, X] = fmtE(x, P - 1, up);
      if (P > X && X >= -4) body = fmtF(x, P - 1 - X); else body = es;
      if (!flags.includes('#')) {
        const ei = body.search(/[eE]/); let mant = ei >= 0 ? body.slice(0, ei) : body; const exp = ei >= 0 ? body.slice(ei) : '';
        if (mant.includes('.')) mant = mant.replace(/0+$/, '').replace(/\.$/, '');
        body = mant + exp;
      }
    } else { body = x.toString(16); body = '0x' + body + 'p+0'; }
    return { neg, body };
  }
  let fbuf = new Uint8Array(256);
  function format(fp, args) {
    let ai = 0;
    const next = () => ai < args.length ? args[ai++] : 0;
    const out = { length: 0, push(b) { if (this.length >= fbuf.length) { const n = new Uint8Array(fbuf.length * 2); n.set(fbuf); fbuf = n; } fbuf[this.length++] = b; } };
    const pushS = s => { for (let i = 0; i < s.length; i++) { const c = s.charCodeAt(i); if (c < 128) out.push(c); else { const b = te.encode(s.slice(i)); for (let k = 0; k < b.length; k++) out.push(b[k]); return; } } };
    for (let p = fp; ; p++) {
      const ch = U8[p];
      if (!ch) break;
      if (ch !== 37) { out.push(ch); continue; }
      if (U8[p + 1] === 100 && !(args.length > ai && typeof args[ai] === 'bigint')) { p++; const v = ai < args.length ? args[ai++] | 0 : 0; pushS(String(v)); continue; }
      if (U8[p + 1] === 108 && (U8[p + 2] === 100 || (U8[p + 2] === 108 && U8[p + 3] === 100))) { p += U8[p + 2] === 100 ? 2 : 3; const v = next(); pushS(String(typeof v === 'bigint' ? BigInt.asIntN(64, v) : Math.trunc(v))); continue; }
      p++;
      let flags = '';
      while ('-+ #0'.includes(String.fromCharCode(U8[p])) && U8[p]) flags += String.fromCharCode(U8[p++]);
      let width = 0, prec = -1;
      if (U8[p] === 42) { width = Number(next()); if (width < 0) { flags += '-'; width = -width; } p++; } else while (U8[p] >= 48 && U8[p] <= 57) width = width * 10 + U8[p++] - 48;
      if (U8[p] === 46) { p++; prec = 0; if (U8[p] === 42) { prec = Number(next()); if (prec < 0) prec = -1; p++; } else while (U8[p] >= 48 && U8[p] <= 57) prec = prec * 10 + U8[p++] - 48; }
      let len = '';
      while ('hlLqjzt'.includes(String.fromCharCode(U8[p])) && U8[p]) len += String.fromCharCode(U8[p++]);
      const c = String.fromCharCode(U8[p]);
      if (!U8[p]) break;
      let s = '', sign = '', isNum = false;
      if (c === '%') { out.push(37); continue; }
      if (c === 'd' || c === 'i' || c === 'u' || c === 'x' || c === 'X' || c === 'o') {
        let v = toBig(next());
        const bits = len === 'hh' ? 8 : len === 'h' ? 16 : (len === 'l' || len === 'll' || len === 'z' || len === 'j' || len === 't' || len === 'q' || len === 'L') ? 64 : 32;
        if (c === 'd' || c === 'i') { v = BigInt.asIntN(bits, v); if (v < 0n) { sign = '-'; v = -v; } else if (flags.includes('+')) sign = '+'; else if (flags.includes(' ')) sign = ' '; }
        else v = BigInt.asUintN(bits, v);
        s = c === 'x' ? v.toString(16) : c === 'X' ? v.toString(16).toUpperCase() : c === 'o' ? v.toString(8) : v.toString();
        if (prec >= 0) { if (prec === 0 && v === 0n) s = ''; s = s.padStart(prec, '0'); }
        if (flags.includes('#')) { if (c === 'o' && s[0] !== '0') s = '0' + s; if ((c === 'x' || c === 'X') && v !== 0n) sign = c === 'x' ? '0x' : '0X'; }
        isNum = prec < 0;
      } else if ('fFeEgGaA'.includes(c)) {
        const f = fmtFloat(Number(next()), c, prec, flags);
        sign = f.neg ? '-' : flags.includes('+') ? '+' : flags.includes(' ') ? ' ' : ''; s = f.body; isNum = /\d/.test(s);
        if (flags.includes('#') && prec === 0 && !s.includes('.') && (c === 'f' || c === 'F')) s += '.';
      } else if (c === 'c') { const b = [Number(toBig(next()) & 255n)]; padOut(out, b, width, flags); continue; }
      else if (c === 's') {
        const a = Number(next());
        let b;
        if (!a) b = te.encode(prec >= 0 && prec < 6 ? '' : '(null)');
        else { let n = 0; while (U8[a + n] && (prec < 0 || n < prec)) n++; b = U8.slice(a, a + n); }
        padOut(out, b, width, flags); continue;
      } else if (c === 'p') { const a = Number(next()); s = a ? '0x' + a.toString(16) : '(nil)'; }
      else if (c === 'n') { const a = Number(next()); if (a) I32[a >> 2] = out.length; continue; }
      else { out.push(37); pushS(flags + c); continue; }
      let body = sign + s;
      if (body.length < width) {
        if (flags.includes('-')) body = body + ' '.repeat(width - body.length);
        else if (flags.includes('0') && isNum) body = sign + s.padStart(width - sign.length, '0');
        else body = body.padStart(width, ' ');
      }
      pushS(body);
    }
    return out.length;
  }
  function padOut(out, b, width, flags) {
    const pad = Math.max(0, width - b.length);
    if (!flags.includes('-')) for (let i = 0; i < pad; i++) out.push(32);
    for (const x of b) out.push(x);
    if (flags.includes('-')) for (let i = 0; i < pad; i++) out.push(32);
  }

  /* ---------- input ---------- */
  let inPos = 0;
  const stdin = { get: () => inPos < stdinBytes.length ? stdinBytes[inPos++] : -1, unget: () => { if (inPos > 0) inPos--; } };
  function strSrc(p) { let q = p; return { get: () => U8[q] ? U8[q++] : -1, unget: () => { if (q > p) q--; } }; }
  const isWS = c => c === 32 || (c >= 9 && c <= 13);
  function scan(src, fp, args) {
    let n = 0, ai = 0, any = false;
    for (let p = fp; U8[p]; p++) {
      const ch = U8[p];
      if (isWS(ch)) { let c; while ((c = src.get()) !== -1 && isWS(c)); if (c !== -1) src.unget(); continue; }
      if (ch !== 37 || U8[p + 1] === 37) {
        if (ch === 37) p++;
        const c = src.get(); if (c === -1) return any ? n : -1; if (c !== U8[p]) { src.unget(); return n; } continue;
      }
      p++;
      let skip = false; if (U8[p] === 42) { skip = true; p++; }
      let width = 0; while (U8[p] >= 48 && U8[p] <= 57) width = width * 10 + U8[p++] - 48;
      let len = ''; while ('hlLqjzt'.includes(String.fromCharCode(U8[p])) && U8[p]) len += String.fromCharCode(U8[p++]);
      const cv = String.fromCharCode(U8[p]);
      if (cv === 'n') { if (!skip) storeInt(Number(args[ai++]), 4, BigInt(0)); continue; }
      if (cv !== 'c' && cv !== '[') { let c; while ((c = src.get()) !== -1 && isWS(c)); if (c === -1) return any ? n : -1; src.unget(); }
      const wmax = width || Infinity;
      if (cv === 'c') {
        const w = width || 1; const dst = skip ? 0 : Number(args[ai++]);
        for (let i = 0; i < w; i++) { const c = src.get(); if (c === -1) return any ? n : -1; if (dst) U8[dst + i] = c; }
        any = true; if (!skip) n++; continue;
      }
      if (cv === 's' || cv === '[') {
        let set = null, neg = false;
        if (cv === '[') { p++; if (U8[p] === 94) { neg = true; p++; } set = []; if (U8[p] === 93) { set.push(93); p++; } while (U8[p] && U8[p] !== 93) { if (U8[p + 1] === 45 && U8[p + 2] && U8[p + 2] !== 93) { for (let k = U8[p]; k <= U8[p + 2]; k++) set.push(k); p += 3; } else set.push(U8[p++]); } }
        const dst = skip ? 0 : Number(args[ai++]); let i = 0, c;
        while (i < wmax && (c = src.get()) !== -1) {
          const ok = set ? (set.includes(c) !== neg) : !isWS(c);
          if (!ok) { src.unget(); break; }
          if (dst) U8[dst + i] = c; i++;
        }
        if (!i) return any ? n : (c === -1 ? -1 : n);
        if (dst) U8[dst + i] = 0; any = true; if (!skip) n++; continue;
      }
      let t = ''; let c;
      const take = re => { while (t.length < wmax && (c = src.get()) !== -1) { if (re.test(t + String.fromCharCode(c))) t += String.fromCharCode(c); else { src.unget(); break; } } };
      if ('diuxXo'.includes(cv)) {
        const base = cv === 'x' || cv === 'X' ? 16 : cv === 'o' ? 8 : cv === 'i' ? 0 : 10;
        take(base === 16 ? /^[+-]?(0[xX]?)?[0-9a-fA-F]*$/ : base === 8 ? /^[+-]?[0-7]*$/ : base === 0 ? /^[+-]?(0[xX]?[0-9a-fA-F]*|[0-9]*)$/ : /^[+-]?[0-9]*$/);
        if (!/[0-9a-fA-F]/.test(t)) return any ? n : n;
        let v; const neg = t[0] === '-'; let d = t.replace(/^[+-]/, '');
        if (base === 16 || (base === 0 && /^0[xX]/.test(d))) v = BigInt('0x' + (d.replace(/^0[xX]/, '') || '0')); else if (base === 8 || (base === 0 && /^0/.test(d))) v = BigInt('0o' + (d || '0')); else v = BigInt(d);
        if (neg) v = -v;
        if (!skip) { const sz = len === 'hh' ? 1 : len === 'h' ? 2 : len ? 8 : 4; storeInt(Number(args[ai++]), sz, v); n++; }
        any = true; continue;
      }
      if ('fFeEgGaA'.includes(cv)) {
        take(/^[+-]?(inf|nan|[0-9]*\.?[0-9]*([eE][+-]?[0-9]*)?)$/i);
        if (!/[0-9]|inf|nan/i.test(t)) return n;
        const v = parseFloat(t);
        if (!skip) { const a = Number(args[ai++]); if (len === 'l' || len === 'L') F64[a >> 3] = v; else F32[a >> 2] = v; n++; }
        any = true; continue;
      }
      throw new Trap(`scanf: format %${cv} is not supported`, 1);
    }
    return n;
  }

  /* ---------- rand (same numbers as glibc) ---------- */
  let rs = null, rf = 3, rr = 0;
  function srand(seed) {
    seed = seed | 0; if (seed === 0) seed = 1;
    rs = new Int32Array(31); rs[0] = seed; let w = seed;
    for (let i = 1; i < 31; i++) { const hi = Math.trunc(w / 127773), lo = w % 127773; w = 16807 * lo - 2836 * hi; if (w < 0) w += 2147483647; rs[i] = w; }
    rf = 3; rr = 0; for (let i = 0; i < 310; i++) rand();
  }
  function rand() {
    if (!rs) srand(1);
    rs[rf] = (rs[rf] + rs[rr]) | 0; const r = (rs[rf] >>> 1) & 0x7fffffff;
    rf = (rf + 1) % 31; rr = (rr + 1) % 31; return r;
  }

  /* ---------- library ---------- */
  let mod = null;
  const callFn = p => { const f = mod.FT[p]; if (!f) throw new Trap('call through a bad function pointer', 139); return f; };
  const atex = []; let tokSave = 0;
  const envCache = new Map();
  const CT = c => (c >= 0 && c < 128) ? c : -1;
  const F = {
    printf: (f, ...a) => { const n = format(f, a); write(1, fbuf.slice(0, n)); return n; },
    fprintf: (s, f, ...a) => { const n = format(f, a); write(s === 3 ? 2 : 1, fbuf.slice(0, n)); return n; },
    sprintf: (d, f, ...a) => { const n = format(f, a); for (let i = 0; i < n; i++) U8[d + i] = fbuf[i]; U8[d + n] = 0; return n; },
    snprintf: (d, n, f, ...a) => { const L = format(f, a); n = Number(n); if (n > 0) { const k = Math.min(n - 1, L); for (let i = 0; i < k; i++) U8[d + i] = fbuf[i]; U8[d + k] = 0; } return L; },
    puts: s => { write(1, sbytes(s)); write(1, Uint8Array.of(10)); return 1; },
    putchar: c => { write(1, Uint8Array.of(c & 255)); return c & 255; },
    fputs: (s, f) => { write(f === 3 ? 2 : 1, sbytes(s)); return 1; },
    fputc: (c, f) => { write(f === 3 ? 2 : 1, Uint8Array.of(c & 255)); return c & 255; },
    putc: (c, f) => F.fputc(c, f),
    fwrite: (p, sz, n, f) => { const k = Number(sz) * Number(n); write(f === 3 ? 2 : 1, U8.slice(p, p + k)); return n; },
    getchar: () => stdin.get(), getc: () => stdin.get(), fgetc: () => stdin.get(), ungetc: c => { stdin.unget(); return c; },
    fgets: (d, n, f) => {
      if (n <= 0) return 0; let i = 0, c;
      while (i < n - 1 && (c = stdin.get()) !== -1) { U8[d + i++] = c; if (c === 10) break; }
      if (!i) return 0; U8[d + i] = 0; return d;
    },
    scanf: (f, ...a) => scan(stdin, f, a), fscanf: (s, f, ...a) => scan(stdin, f, a), sscanf: (s, f, ...a) => scan(strSrc(s), f, a),
    fflush: () => 0, setvbuf: () => 0, setbuf: () => { }, perror: s => { wstr(2, (s ? sjs(s) + ': ' : '') + 'Success\n'); },
    malloc, calloc, realloc, free,
    exit: c => { throw new Exit(c & 255); }, abort: () => { throw new Trap('Aborted (abort was called)', 134); }, atexit: f => { atex.push(f); return 0; },
    atoi: s => Number(BigInt.asIntN(32, parseIntC(s, 10).v)), atol: s => BigInt.asIntN(64, parseIntC(s, 10).v), atoll: s => BigInt.asIntN(64, parseIntC(s, 10).v),
    strtol: (s, e, b) => strto(s, e, b, 64, false), strtoll: (s, e, b) => strto(s, e, b, 64, false), strtoul: (s, e, b) => strto(s, e, b, 64, true), strtoull: (s, e, b) => strto(s, e, b, 64, true),
    atof: s => parseFloatC(s).v, strtod: (s, e) => { const r = parseFloatC(s); if (e) U32[e >> 2] = r.end; return r.v; },
    abs: x => x < 0 ? -x | 0 : x, labs: x => x < 0n ? BigInt.asIntN(64, -x) : x, llabs: x => x < 0n ? BigInt.asIntN(64, -x) : x, __builtin_abs: x => x < 0 ? -x | 0 : x,
    qsort: (base, n, sz, cmp) => {
      n = Number(n); sz = Number(sz); if (n < 2) return; const f = callFn(cmp);
      const idx = new Array(n); for (let i = 0; i < n; i++) idx[i] = i;
      const tmp = U8.slice(base, base + n * sz);
      const scratch = malloc(n * sz); U8.set(tmp, scratch);
      idx.sort((i, j) => f(scratch + i * sz, scratch + j * sz));
      for (let k = 0; k < n; k++) U8.set(tmp.subarray(idx[k] * sz, idx[k] * sz + sz), base + k * sz);
      free(scratch);
    },
    bsearch: (key, base, n, sz, cmp) => {
      n = Number(n); sz = Number(sz); const f = callFn(cmp); let l = 0, u = n;
      while (l < u) { const i = (l + u) >>> 1, p = base + i * sz, c = f(key, p); if (c < 0) u = i; else if (c > 0) l = i + 1; else return p; }
      return 0;
    },
    rand, srand: s => srand(s),
    getenv: s => { const k = sjs(s); if (!(k in env)) return 0; if (!envCache.has(k)) envCache.set(k, cstr(String(env[k]))); return envCache.get(k); },
    div: (a, b) => { if (b === 0) throw new Trap('Floating point exception: integer division by zero', 136); const p = divBuf || (divBuf = malloc(8)); I32[p >> 2] = (a / b) | 0; I32[(p >> 2) + 1] = (a % b) | 0; return p; },
    strlen: s => BigInt(slen(s)),
    strcpy: (d, s) => { const n = slen(s); U8.copyWithin(d, s, s + n + 1); return d; },
    strncpy: (d, s, n) => { n = Number(n); let i = 0; for (; i < n && U8[s + i]; i++) U8[d + i] = U8[s + i]; for (; i < n; i++) U8[d + i] = 0; return d; },
    strcat: (d, s) => { const e = d + slen(d), n = slen(s); U8.copyWithin(e, s, s + n + 1); return d; },
    strncat: (d, s, n) => { n = Number(n); let e = d + slen(d), i = 0; for (; i < n && U8[s + i]; i++) U8[e + i] = U8[s + i]; U8[e + i] = 0; return d; },
    strcmp: (a, b) => { for (; ; a++, b++) { const x = U8[a], y = U8[b]; if (x !== y) return x < y ? -1 : 1; if (!x) return 0; } },
    strncmp: (a, b, n) => { n = Number(n); for (let i = 0; i < n; i++) { const x = U8[a + i], y = U8[b + i]; if (x !== y) return x < y ? -1 : 1; if (!x) return 0; } return 0; },
    strchr: (s, c) => { c &= 255; for (; ; s++) { if (U8[s] === c) return s; if (!U8[s]) return 0; } },
    strrchr: (s, c) => { c &= 255; let r = 0; for (; ; s++) { if (U8[s] === c) r = s; if (!U8[s]) return r; } },
    strstr: (h, n) => { const nl = slen(n); if (!nl) return h; for (; U8[h]; h++) { let k = 0; while (k < nl && U8[h + k] === U8[n + k]) k++; if (k === nl) return h; } return 0; },
    strdup: s => { const n = slen(s), p = malloc(n + 1); if (p) U8.copyWithin(p, s, s + n + 1); return p; },
    strndup: (s, m) => { let n = 0; m = Number(m); while (n < m && U8[s + n]) n++; const p = malloc(n + 1); U8.copyWithin(p, s, s + n); U8[p + n] = 0; return p; },
    strtok: (s, d) => {
      if (!s) s = tokSave; if (!s) return 0;
      const ds = new Set(sbytes(d));
      while (U8[s] && ds.has(U8[s])) s++;
      if (!U8[s]) { tokSave = 0; return 0; }
      let e = s; while (U8[e] && !ds.has(U8[e])) e++;
      if (U8[e]) { U8[e] = 0; tokSave = e + 1; } else tokSave = 0;
      return s;
    },
    strspn: (s, a) => { const st = new Set(sbytes(a)); let n = 0; while (U8[s + n] && st.has(U8[s + n])) n++; return BigInt(n); },
    strcspn: (s, a) => { const st = new Set(sbytes(a)); let n = 0; while (U8[s + n] && !st.has(U8[s + n])) n++; return BigInt(n); },
    strpbrk: (s, a) => { const st = new Set(sbytes(a)); for (; U8[s]; s++) if (st.has(U8[s])) return s; return 0; },
    memset: (d, c, n) => { U8.fill(c & 255, d, d + Number(n)); return d; },
    memcpy: (d, s, n) => { n = Number(n); U8.copyWithin(d, s, s + n); return d; },
    memmove: (d, s, n) => { n = Number(n); U8.copyWithin(d, s, s + n); return d; },
    memcmp: (a, b, n) => { n = Number(n); for (let i = 0; i < n; i++) if (U8[a + i] !== U8[b + i]) return U8[a + i] < U8[b + i] ? -1 : 1; return 0; },
    memchr: (s, c, n) => { n = Number(n); c &= 255; for (let i = 0; i < n; i++) if (U8[s + i] === c) return s + i; return 0; },
    strerror: () => errStr || (errStr = cstr('Success')),
    sqrt: Math.sqrt, cbrt: Math.cbrt, pow: Math.pow, fabs: Math.abs, floor: Math.floor, ceil: Math.ceil, trunc: Math.trunc,
    round: x => x < 0 ? -Math.round(-x) : Math.round(x), rint: x => { const r = Math.round(x); return (Math.abs(x % 1) === 0.5) ? 2 * Math.round(x / 2) : r; },
    lround: x => BigInt(x < 0 ? -Math.round(-x) : Math.round(x)), llround: x => BigInt(x < 0 ? -Math.round(-x) : Math.round(x)), lrint: x => BigInt(F.rint(x)),
    fmod: (a, b) => a % b, exp: Math.exp, exp2: x => 2 ** x, log: Math.log, log2: Math.log2, log10: Math.log10, log1p: Math.log1p,
    sin: Math.sin, cos: Math.cos, tan: Math.tan, asin: Math.asin, acos: Math.acos, atan: Math.atan, atan2: Math.atan2, sinh: Math.sinh, cosh: Math.cosh, tanh: Math.tanh,
    hypot: Math.hypot, fmin: (a, b) => a !== a ? b : b !== b ? a : Math.min(a, b), fmax: (a, b) => a !== a ? b : b !== b ? a : Math.max(a, b),
    copysign: (a, b) => (b < 0 || Object.is(b, -0)) ? -Math.abs(a) : Math.abs(a), nextafter: (a, b) => nextAfter(a, b), ldexp: (x, e) => x * 2 ** e,
    frexp: (x, ep) => { if (x === 0 || !isFinite(x)) { I32[ep >> 2] = 0; return x; } let e = Math.max(-1073, Math.floor(Math.log2(Math.abs(x))) + 1); let m = x * 2 ** -e; while (Math.abs(m) < 0.5) { m *= 2; e--; } while (Math.abs(m) >= 1) { m /= 2; e++; } I32[ep >> 2] = e; return m; },
    lgamma: x => lgamma(x), tgamma: x => { if (x === Math.floor(x) && x > 0 && x < 171) { let r = 1; for (let i = 2; i < x; i++) r *= i; return r; } return (x < 0.5 ? Math.PI / (Math.sin(Math.PI * x) * Math.exp(lgamma(1 - x))) : Math.exp(lgamma(x))); }, erf: x => erf(x),
    sqrtl: Math.sqrt, fabsl: Math.abs, powl: Math.pow, logl: Math.log, expl: Math.exp, floorl: Math.floor, ceill: Math.ceil, roundl: x => x < 0 ? -Math.round(-x) : Math.round(x), log2l: Math.log2, log10l: Math.log10, fmodl: (a, b) => a % b,
    sqrtf: x => Math.fround(Math.sqrt(x)), fabsf: x => Math.abs(x), floorf: Math.floor, ceilf: Math.ceil, roundf: x => Math.fround(F.round(x)), powf: (a, b) => Math.fround(a ** b), fmodf: (a, b) => Math.fround(a % b),
    sinf: x => Math.fround(Math.sin(x)), cosf: x => Math.fround(Math.cos(x)), expf: x => Math.fround(Math.exp(x)), logf: x => Math.fround(Math.log(x)),
    __builtin_inff: () => Infinity, __builtin_nanf: () => NaN, __builtin_inf: () => Infinity,
    __builtin_isnan: x => x !== x ? 1 : 0, __builtin_isinf: x => x === Infinity ? 1 : x === -Infinity ? -1 : 0, __builtin_isfinite: x => isFinite(x) ? 1 : 0, __builtin_signbit: x => (x < 0 || Object.is(x, -0)) ? 1 : 0,
    isalpha: c => (c = CT(c), (c >= 65 && c <= 90) || (c >= 97 && c <= 122) ? 1024 : 0), isdigit: c => (c >= 48 && c <= 57 ? 2048 : 0),
    isalnum: c => (F.isalpha(c) || F.isdigit(c) ? 8 : 0), isspace: c => (c === 32 || (c >= 9 && c <= 13) ? 8192 : 0),
    isupper: c => (c >= 65 && c <= 90 ? 256 : 0), islower: c => (c >= 97 && c <= 122 ? 512 : 0), isxdigit: c => (/[0-9a-fA-F]/.test(String.fromCharCode(c)) && c < 128 ? 4096 : 0),
    isprint: c => (c >= 32 && c < 127 ? 16384 : 0), isgraph: c => (c > 32 && c < 127 ? 32768 : 0), iscntrl: c => ((c >= 0 && c < 32) || c === 127 ? 2 : 0),
    ispunct: c => (c > 32 && c < 127 && !F.isalnum(c) ? 4 : 0), isblank: c => (c === 32 || c === 9 ? 1 : 0),
    toupper: c => (c >= 97 && c <= 122 ? c - 32 : c), tolower: c => (c >= 65 && c <= 90 ? c + 32 : c),
    time: p => { const t = BigInt(Math.floor(Date.now() / 1000)); if (p) B64[p >> 3] = t; return t; },
    clock: () => BigInt(Math.round((now() - t0) * 1000)), difftime: (a, b) => Number(a - b),
    __assert_fail: (e, f, l, fn) => { wstr(2, `${opts.prog || 'a.out'}: ${sjs(f)}:${l}: ${sjs(fn)}: Assertion \`${sjs(e)}' failed.\n`); throw new Trap('Aborted (an assert failed)', 134); },
    __builtin_popcount: x => pop32(x), __builtin_popcountl: x => pop64(x), __builtin_popcountll: x => pop64(x),
    __builtin_ctz: x => x ? 31 - Math.clz32(x & -x) : 32, __builtin_ctzl: x => ctz64(x), __builtin_ctzll: x => ctz64(x),
    __builtin_clz: x => Math.clz32(x), __builtin_clzl: x => clz64(x), __builtin_clzll: x => clz64(x),
    __builtin_parity: x => pop32(x) & 1, __builtin_parityll: x => pop64(x) & 1,
    __builtin_ffs: x => x ? 32 - Math.clz32(x & -x) : 0, __builtin_ffsll: x => x ? ctz64(BigInt.asUintN(64, x)) + 1 : 0,
    __builtin_bswap32: x => ((x & 255) << 24 | (x >> 8 & 255) << 16 | (x >> 16 & 255) << 8 | x >>> 24) >>> 0,
    __builtin_bswap64: x => { let r = 0n; for (let i = 0; i < 8; i++) { r = (r << 8n) | (x & 255n); x >>= 8n; } return r; },
    __builtin_trap: () => { throw new Trap('Illegal instruction (__builtin_trap)', 132); },
  };
  let divBuf = 0, errStr = 0;
  const now = () => (typeof performance !== 'undefined' ? performance.now() : Date.now());
  const t0 = now();
  function lgamma(x) {
    if (x === 1 || x === 2) return 0;
    if (x < 0.5) return Math.log(Math.PI / Math.abs(Math.sin(Math.PI * x))) - lgamma(1 - x);
    const g = 7, c = [0.99999999999980993, 676.5203681218851, -1259.1392167224028, 771.32342877765313, -176.61502916214059, 12.507343278686905, -0.13857109526572012, 9.9843695780195716e-6, 1.5056327351493116e-7];
    x -= 1; let a = c[0]; const t = x + g + 0.5; for (let i = 1; i < 9; i++) a += c[i] / (x + i);
    return 0.5 * Math.log(2 * Math.PI) + (x + 0.5) * Math.log(t) - t + Math.log(a);
  }
  function erf(x) { const s = Math.sign(x); x = Math.abs(x); const t = 1 / (1 + 0.3275911 * x); const y = 1 - (((((1.061405429 * t - 1.453152027) * t) + 1.421413741) * t - 0.284496736) * t + 0.254829592) * t * Math.exp(-x * x); return s * y; }
  function pop32(x) { x = x - ((x >>> 1) & 0x55555555); x = (x & 0x33333333) + ((x >>> 2) & 0x33333333); return (((x + (x >>> 4)) & 0x0f0f0f0f) * 0x01010101) >>> 24; }
  function pop64(x) { x = BigInt.asUintN(64, x); return pop32(Number(x & 0xffffffffn)) + pop32(Number(x >> 32n)); }
  function ctz64(x) { x = BigInt.asUintN(64, x); if (!x) return 64; const lo = Number(x & 0xffffffffn); return lo ? 31 - Math.clz32(lo & -lo) : 32 + F.__builtin_ctz(Number(x >> 32n)); }
  function clz64(x) { x = BigInt.asUintN(64, x); const hi = Number(x >> 32n); return hi ? Math.clz32(hi) : 32 + Math.clz32(Number(x & 0xffffffffn)); }
  function nextAfter(a, b) { if (a !== a || b !== b) return NaN; if (a === b) return b; if (a === 0) return b > 0 ? 5e-324 : -5e-324; DV.setFloat64(0, a, true); let bits = DV.getBigUint64(0, true); bits += (b > a) === (a > 0) ? 1n : -1n; DV.setBigUint64(0, bits, true); const r = DV.getFloat64(0, true); DV.setFloat64(0, 0, true); return r; }
  function parseIntC(s, base) {
    let p = s; while (isWS(U8[p])) p++;
    let neg = false; if (U8[p] === 45 || U8[p] === 43) { neg = U8[p] === 45; p++; }
    if ((base === 0 || base === 16) && U8[p] === 48 && (U8[p + 1] | 32) === 120 && /[0-9a-f]/i.test(String.fromCharCode(U8[p + 2]))) { p += 2; base = 16; }
    else if (base === 0) base = U8[p] === 48 ? 8 : 10;
    let v = 0n, any = false;
    for (; ; p++) {
      const c = U8[p]; const d = c >= 48 && c <= 57 ? c - 48 : (c | 32) >= 97 && (c | 32) <= 122 ? (c | 32) - 87 : 99;
      if (d >= base) break; v = v * BigInt(base) + BigInt(d); any = true;
    }
    return { v: neg ? -v : v, end: any ? p : s };
  }
  function strto(s, e, b, bits, u) {
    const r = parseIntC(s, b); if (e) U32[e >> 2] = r.end, U32[(e >> 2) + 1] = 0;
    let v = r.v;
    if (u) return BigInt.asUintN(64, v);
    if (v > 2n ** 63n - 1n) v = 2n ** 63n - 1n; if (v < -(2n ** 63n)) v = -(2n ** 63n);
    return v;
  }
  function parseFloatC(s) {
    let p = s; while (isWS(U8[p])) p++;
    let t = ''; const st = p;
    while (U8[p] && /[0-9eE.+\-xXa-fA-FinfINFnaNAtyY]/.test(String.fromCharCode(U8[p]))) t += String.fromCharCode(U8[p++]);
    const m = t.match(/^[+-]?(inf(inity)?|nan|(\d+\.?\d*|\.\d+)([eE][+-]?\d+)?)/i);
    if (!m) return { v: 0, end: s };
    return { v: parseFloat(m[0].replace(/^([+-]?)inf(inity)?$/i, '$1Infinity')) || (/nan/i.test(m[0]) ? NaN : 0), end: st + m[0].length };
  }

  /* ---------- start ---------- */
  const $rt = { M, H, F, SP0, SL };
  let code = 0, trap = null, js = null;
  try { js = new Function('$rt', prog.js); }
  catch (e) { return { code: 1, error: 'internal compiler error: ' + e.message, out: outChunks, leaks: null }; }
  try {
    mod = js($rt);
    mod.init();
    let argv = 0;
    if (mod.nparams >= 2) { argv = malloc(16); U32[argv >> 2] = cstr(opts.prog || './a.out'); U32[(argv >> 2) + 2] = 0; }
    const r = mod.nparams >= 2 ? mod.main(1, argv) : mod.main();
    code = (typeof r === 'bigint' ? Number(r & 255n) : (r | 0) & 255);
    runAtexit();
  } catch (e) {
    if (e instanceof Exit) { code = e.code; try { runAtexit(); } catch (e2) { } }
    else if (e instanceof Trap) { code = e.code; trap = e.msg; }
    else if (e instanceof RangeError && /call stack/i.test(e.message)) { code = 139; trap = 'Stack overflow: the recursion is too deep for the browser'; }
    else if (e instanceof CC.CError) { code = 1; trap = e.message; }
    else { code = 1; trap = 'internal error: ' + (e && e.message || e); if (opts.debug) throw e; }
  }
  function runAtexit() { while (atex.length) callFn(atex.pop())(); }
  return { code, trap, out: outChunks, leaks: { blocks: liveN, bytes: liveB }, heapUsed: brk - HEAP0 };
}
CC.run = run;
})(globalThis);
