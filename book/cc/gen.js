/* DSA-in-C book: code generator of the in-browser C compiler. Turns the syntax tree into JavaScript.
   Memory is one ArrayBuffer; int is a JS number, long and long long are BigInt, pointers are byte addresses.
   Plain JavaScript, no library. MIT License. */
(function (G) {
'use strict';
const CC = G.CC = G.CC || {};
const { CError, T, ptr, arr, isInt, isFl, isArith, isPtr, isAgg, isScalar, is64, tname } = CC;

const DATA_BASE = 4096;
/* functions written in rt.js */
const RTF = new Set(('printf fprintf sprintf snprintf puts putchar fputs fputc putc getchar getc fgetc ungetc fgets scanf sscanf fscanf fflush setvbuf setbuf perror fwrite ' +
  'malloc calloc realloc free exit abort atexit atoi atol atoll atof strtol strtoll strtoul strtoull strtod abs labs llabs qsort bsearch rand srand getenv div ' +
  'strlen strcpy strncpy strcat strncat strcmp strncmp strchr strrchr strstr strdup strndup strtok strspn strcspn strpbrk memset memcpy memmove memcmp memchr strerror ' +
  'sqrt cbrt pow fabs floor ceil round trunc fmod exp exp2 log log2 log10 log1p sin cos tan asin acos atan atan2 sinh cosh tanh hypot fmin fmax copysign nextafter lround llround rint lrint ldexp frexp ' +
  'lgamma tgamma erf sqrtl fabsl powl logl expl floorl ceill roundl log2l log10l fmodl sqrtf fabsf floorf ceilf roundf powf fmodf sinf cosf expf logf __builtin_inff __builtin_nanf __builtin_inf __builtin_isnan __builtin_isinf __builtin_isfinite __builtin_signbit ' +
  'isalpha isdigit isalnum isspace isupper islower ispunct isxdigit isprint iscntrl isgraph isblank toupper tolower time clock difftime __assert_fail ' +
  '__builtin_popcount __builtin_popcountl __builtin_popcountll __builtin_ctz __builtin_ctzl __builtin_ctzll __builtin_clz __builtin_clzl __builtin_clzll __builtin_parity __builtin_parityll __builtin_ffs __builtin_ffsll ' +
  '__builtin_abs __builtin_bswap32 __builtin_bswap64 __builtin_trap').split(' '));

const lit = v => typeof v === 'bigint' ? (v < 0n ? `(${v}n)` : `${v}n`) : Object.is(v, -0) ? '(-0)' : v !== v ? 'NaN' : v === Infinity ? 'Infinity' : v === -Infinity ? '(-Infinity)' : v < 0 ? `(${v})` : String(v);
const addOff = (a, k) => !k ? a : typeof a === 'number' ? a + k : `(${a}+${k})`;
const isNullConst = x => x.cst !== undefined && ((isInt(x.t) && (x.cst === 0 || x.cst === 0n)) || (isPtr(x.t) && x.cst === 0));
const aggEq = (a, b) => a === b || (!!a && !!b && isAgg(a) && a.k === b.k && !!a.tag && a.tag === b.tag && a.sz === b.sz);
const sameT = (a, b) => {
  if (a === b || aggEq(a, b)) return true;
  if (a.k !== b.k) return false;
  if (a.k === 'int' || a.k === 'fl') return a.n === b.n;
  if (a.k === 'ptr') return a.to.k === 'void' || b.to.k === 'void' || sameT(a.to, b.to);
  if (a.k === 'arr') return sameT(a.of, b.of);
  if (a.k === 'fn') return sameT(a.ret, b.ret) && a.params.length === b.params.length;
  return false;
};
function promote(t) { return isInt(t) && t.r < 4 ? T.int : t; }
function usual(a, b) {
  if (a.k === 'fl' || b.k === 'fl') return (a.n === 'double' || b.n === 'double') ? T.double : (a.k === 'fl' ? a : b);
  a = promote(a); b = promote(b);
  if (a.n === b.n) return a;
  if (a.u === b.u) return a.r >= b.r ? a : b;
  const [u, s] = a.u ? [a, b] : [b, a];
  if (u.r >= s.r) return u;
  if (s.sz > u.sz) return s;
  return { long: T.ulong, llong: T.ullong, int: T.uint, i128: T.u128 }[s.n];
}
const MEM = { bool: 'U8', char: 'I8', schar: 'I8', uchar: 'U8', short: 'I16', ushort: 'U16', int: 'I32', uint: 'U32', long: 'B64', llong: 'B64', ulong: 'BU64', ullong: 'BU64', float: 'F32', double: 'F64' };
const SH = { 1: '', 2: '>>1', 4: '>>2', 8: '>>3' };
function view(t) { if (isPtr(t) || t.k === 'fn') return ['U32', '>>2']; const v = MEM[t.n]; if (!v) throw new Error('no view for ' + tname(t)); const sz = t.ld ? 8 : t.sz; return [v, SH[sz]]; }
function load(t, a) { if (t.sz === 16 && isInt(t)) return `$ld128(${a},${t.u})`; const [v, s] = view(t); return s ? `${v}[(${a})${s}]` : `${v}[${a}]`; }
function store(t, a, val) { if (t.sz === 16 && isInt(t)) return `$st128(${a},${val})`; const [v, s] = view(t); return s ? `(${v}[(${a})${s}]=${val})` : `(${v}[${a}]=${val})`; }

/* helpers that constant folding may call */
const H = {
  $di: (a, b) => { if (b === 0) throw new CError('division by zero'); return (a / b) | 0; },
  $mi: (a, b) => { if (b === 0) throw new CError('division by zero'); return (a % b) | 0; },
  $du: (a, b) => { if (b === 0) throw new CError('division by zero'); return Math.floor(a / b) >>> 0; },
  $mu: (a, b) => { if (b === 0) throw new CError('division by zero'); return a % b; },
  $dl: (a, b) => { if (b === 0n) throw new CError('division by zero'); return a / b; },
  $ml: (a, b) => { if (b === 0n) throw new CError('division by zero'); return a % b; },
  $d2b: (x, u) => { x = Math.trunc(x); if (x !== x) return 0n; if (!isFinite(x)) return u ? 0n : -(2n ** 63n); return u ? BigInt.asUintN(64, BigInt(x)) : BigInt.asIntN(64, BigInt(x)); },
};
CC.H = H;
const HN = Object.keys(H);
function evalConst(code) { return new Function(...HN, '"use strict"; return ' + code).apply(null, HN.map(k => H[k])); }

function compile(src, opts) {
  opts = opts || {};
  const file = opts.file || 'main.c';
  const toks = CC.preprocess(CC.PRELUDE, '<built-in>', {}).concat(CC.preprocess(src, file, opts));
  let ast = CC.parse(toks);
  for (const x of opts.extra || []) ast = ast.concat(CC.parse(CC.preprocess(CC.PRELUDE, '<built-in>', {}).concat(CC.preprocess(x.src, x.file, opts))));
  return gen(ast, file);
}
CC.compile = compile;

function gen(ast, file) {
  const err = (m, tok) => { throw new CError(m, tok); };
  /* ---- static data ---- */
  let data = new Uint8Array(1 << 16), dataLen = 0;
  const ensure = n => { if (n > data.length) { let m = data.length; while (m < n) m *= 2; const d2 = new Uint8Array(m); d2.set(data); data = d2; } };
  const dalloc = (sz, al) => { const a = Math.ceil((DATA_BASE + dataLen) / Math.max(al, 1)) * Math.max(al, 1); dataLen = a - DATA_BASE + Math.max(sz, 0); ensure(dataLen); return a; };
  const strs = new Map();
  function strLit(bytes) {
    const key = bytes.join(',');
    if (strs.has(key)) return strs.get(key);
    const a = dalloc(bytes.length + 1, 1);
    data.set(bytes, a - DATA_BASE); strs.set(key, a); return a;
  }
  const dv = () => new DataView(data.buffer);
  function writeConst(t, a, v) {
    const d = dv(), o = a - DATA_BASE;
    if (isPtr(t) || t.k === 'fn') { d.setUint32(o, v >>> 0, true); return; }
    switch (t.n) {
      case 'bool': case 'uchar': d.setUint8(o, v & 255); break; case 'char': case 'schar': d.setInt8(o, v); break;
      case 'short': d.setInt16(o, v, true); break; case 'ushort': d.setUint16(o, v, true); break;
      case 'int': d.setInt32(o, v, true); break; case 'uint': d.setUint32(o, v >>> 0, true); break;
      case 'long': case 'llong': d.setBigInt64(o, v, true); break; case 'ulong': case 'ullong': d.setBigUint64(o, v, true); break;
      case 'float': d.setFloat32(o, v, true); break; case 'double': d.setFloat64(o, v, true); break;
    }
  }

  /* ---- symbols ---- */
  const globals = new Map(), used = new Set(), out = [], initCode = [], regGlobals = [];
  let scopes = [globals], uid = 0;
  const lookup = n => { for (let i = scopes.length - 1; i >= 0; i--) if (scopes[i].has(n)) return scopes[i].get(n); return null; };
  const fnIds = new Map(), FT = [];
  function fnId(sym) { if (!fnIds.has(sym)) { FT.push(sym); fnIds.set(sym, FT.length); } if (sym.builtin) used.add(sym.name); return fnIds.get(sym); }

  /* names whose address is taken anywhere (they live in memory) */
  function addrNames(node, set) {
    if (!node || typeof node !== 'object') return set;
    if (Array.isArray(node)) { for (const x of node) addrNames(x, set); return set; }
    if (node.k === 'un' && node.op === '&') { let a = node.a; while (a.k === 'mem' && !a.arrow || a.k === 'idx') a = a.a; if (a.k === 'id') set.add(a.name); }
    for (const k in node) if (k !== 'tok' && k !== 't' && k !== 'type' && typeof node[k] === 'object') addrNames(node[k], set);
    return set;
  }
  const gAddr = addrNames(ast, new Set());

  /* register all functions first, so a call may come before the definition */
  for (const d of ast) {
    if (d.k === 'fndef') declareFn(d.name, d.type, true, d.tok, d.stor);
    else for (const it of d.items) if (!it.typedef && it.type.k === 'fn') declareFn(it.name, it.type, false, it.tok, it.stor);
  }
  function declareFn(name, type, def, tok, stor) {
    let s = globals.get(name);
    if (s && s.kind !== 'fn') err(`'${name}' is declared as a variable and as a function`, tok);
    if (!s) { s = { kind: 'fn', name, type, js: 'f_' + name, defined: false }; globals.set(name, s); }
    else if (def || (s.type.old && !type.old)) s.type = type;
    if (def) { if (s.defined) err(`function '${name}' is defined twice`, tok); s.defined = true; s.builtin = false; }
    else if (!s.defined && RTF.has(name)) s.builtin = true;
    return s;
  }

  /* ---- function state ---- */
  let F = null;
  const tmp = () => { const n = '$t' + (++F.ntmp); return n; };

  /* ---- expression results: { c: code, t: type, lv, cst, bool } ---- */
  const R = (c, t, extra) => Object.assign({ c, t }, extra);
  function fold(r, parts) {
    if (parts.every(p => p.cst !== undefined)) {
      try { let v = evalConst(r.c); if (r.uw) { v = r.t.u ? BigInt.asUintN(r.t.sz * 8, v) : BigInt.asIntN(r.t.sz * 8, v); r.uw = false; } r.cst = v; r.c = lit(v); } catch (e) { if (e instanceof CError) throw new CError(e.message, r.tok); }
    }
    return r;
  }
  const val = x => x.bool ? `(${x.c}?1:0)` : x.uw ? `BigInt.as${x.t.u ? 'Uint' : 'Int'}N(${x.t.sz * 8},${x.c})` : x.c;
  function rvalT(t) { return t.k === 'arr' ? ptr(t.of) : t.k === 'fn' ? ptr(t) : t; }
  /* converts value x to type to */
  function conv(x, to, tok) {
    let from = x.t;
    if (from.k === 'arr') from = ptr(from.of); else if (from.k === 'fn') from = ptr(from);
    if (to.k === 'void') return R(x.c, T.void);
    if (isAgg(to)) { if (!aggEq(from, to)) err(`cannot convert '${tname(x.t)}' to '${tname(to)}'`, tok); return x; }
    if (isAgg(from)) err(`cannot convert '${tname(from)}' to '${tname(to)}'`, tok);
    if (from.k === 'void') err('a void value is used', tok);
    const c = val(x);
    let r;
    if (to.k === 'int') {
      const fb = is64(from);
      if (to.n === 'bool') r = fb ? `(${c}!==0n?1:0)` : `(${c}?1:0)`;
      else if (to.sz >= 8) {
        if (fb) r = from.u === to.u && from.sz === to.sz ? c : `BigInt.as${to.u ? 'Uint' : 'Int'}N(${to.sz * 8},${c})`;
        else if (isFl(from)) r = `$d2b(${c},${to.u})`;
        else if (to.u && isInt(from) && !from.u) r = `BigInt.asUintN(${to.sz * 8},BigInt(${c}))`;
        else r = `BigInt(${c})`;
      } else {
        if (fb) r = `Number(BigInt.as${to.u ? 'Uint' : 'Int'}N(${to.sz * 8},${c}))`;
        else {
          const f = isInt(from) ? from.n : isFl(from) ? 'fl' : 'ptr';
          let n = isFl(from) ? `(${c}|0)` : c;
          const okInt = ['bool', 'char', 'schar', 'uchar', 'short', 'ushort', 'int'];
          switch (to.n) {
            case 'int': r = okInt.includes(f) || f === 'fl' ? n : `(${n}|0)`; break;
            case 'uint': r = ['bool', 'uchar', 'ushort', 'uint'].includes(f) ? n : `(${n}>>>0)`; break;
            case 'char': case 'schar': r = ['bool', 'char', 'schar'].includes(f) ? n : `(${n}<<24>>24)`; break;
            case 'uchar': r = ['bool', 'uchar'].includes(f) ? n : `(${n}&255)`; break;
            case 'short': r = ['bool', 'char', 'schar', 'uchar', 'short'].includes(f) ? n : `(${n}<<16>>16)`; break;
            case 'ushort': r = ['bool', 'uchar', 'ushort'].includes(f) ? n : `(${n}&65535)`; break;
          }
        }
      }
    } else if (to.k === 'fl') {
      const n = is64(from) ? `Number(${c})` : c;
      r = to.n === 'float' && from.n !== 'float' ? `Math.fround(${n})` : n;
    } else if (to.k === 'ptr') {
      if (isFl(from)) err(`cannot convert '${tname(from)}' to a pointer`, tok);
      r = is64(from) ? `Number(BigInt.asUintN(32,${c}))` : c;
    } else err(`cannot convert to '${tname(to)}'`, tok);
    return fold(R(r, to), [x]);
  }
  const condC = x => { if (isAgg(x.t)) err('a struct cannot be used as a condition', x.tok); return x.uw ? val(x) : x.c; };
  const num = x => is64(x.t) ? (x.cst !== undefined ? lit(Number(x.cst)) : `Number(${val(x)})`) : val(x);

  function arith(op, a, b, tok) {
    let at = rvalT(a.t), bt = rvalT(b.t);
    if (op === '+' || op === '-') {
      if (isPtr(at) && isInt(bt) || isPtr(bt) && isInt(at) && op === '+') {
        const [p, i] = isPtr(at) ? [a, b] : [b, a]; const pt = rvalT(p.t);
        const esz = pt.to.k === 'void' || pt.to.k === 'fn' ? 1 : szOf(pt.to);
        if (!esz && pt.to.k !== 'void') err('pointer arithmetic on an incomplete type', tok);
        const ic = num(i), sc = esz === 1 ? ic : `${ic}*${esz}`;
        return fold(R(`(${p.c}${op}${sc})`, pt), [p, i]);
      }
      if (op === '-' && isPtr(at) && isPtr(bt)) {
        const esz = at.to.k === 'void' ? 1 : szOf(at.to);
        return fold(R(`BigInt((${a.c}-${b.c})/${esz}|0)`, T.long), [a, b]);
      }
    }
    if (!isArith(at) || !isArith(bt)) err(`invalid operands to '${op}' ('${tname(a.t)}' and '${tname(b.t)}')`, tok);
    if (op === '<<' || op === '>>') {
      if (!isInt(at) || !isInt(bt)) err(`'${op}' needs integer operands`, tok);
      const lt = promote(at), ac = conv(a, lt).c;
      if (is64(lt)) {
        const bm = lt.sz * 8 - 1, cnt = is64(bt) ? `(${b.c}&${bm}n)` : `BigInt(${val(b)}&${bm})`;
        const c = op === '<<' ? `BigInt.as${lt.u ? 'Uint' : 'Int'}N(${lt.sz * 8},${ac}<<${cnt})` : `(${ac}>>${cnt})`;
        return fold(R(c, lt), [a, b]);
      }
      const cnt = is64(bt) ? `Number(${b.c}&31n)` : val(b);
      const c = op === '<<' ? (lt.u ? `((${ac}<<${cnt})>>>0)` : `(${ac}<<${cnt})`) : (lt.u ? `(${ac}>>>${cnt})` : `(${ac}>>${cnt})`);
      return fold(R(c, lt), [a, b]);
    }
    const ct = usual(at, bt), x = conv(a, ct, tok).c, y = conv(b, ct, tok).c;
    let c;
    if (ct.k === 'fl') {
      if (op === '%') err("'%' needs integer operands", tok);
      if (/[&|^]/.test(op)) err(`'${op}' needs integer operands`, tok);
      c = `(${x}${op}${y})`; if (ct.n === 'float') c = `Math.fround${c}`;
    } else if (is64(ct)) {
      const w = ct.u ? 'Uint' : 'Int';
      switch (op) {
        case '+': case '-': case '*': { const rx = rvalT(a.t).n === ct.n && !a.bool ? a.c : x, ry = rvalT(b.t).n === ct.n && !b.bool ? b.c : y; return fold(R(`(${rx}${op}${ry})`, ct, { uw: true }), [a, b]); }
        case '/': c = `BigInt.as${w}N(${ct.sz * 8},$dl(${x},${y}))`; break;
        case '%': c = `$ml(${x},${y})`; break;
        case '&': case '|': case '^': c = `(${x}${op}${y})`; break;
      }
    } else if (ct.u) {
      switch (op) {
        case '+': case '-': c = `((${x}${op}${y})>>>0)`; break;
        case '*': c = `(Math.imul(${x},${y})>>>0)`; break;
        case '/': c = `$du(${x},${y})`; break; case '%': c = `$mu(${x},${y})`; break;
        case '&': case '|': case '^': c = `((${x}${op}${y})>>>0)`; break;
      }
    } else {
      switch (op) {
        case '+': case '-': c = `((${x}${op}${y})|0)`; break;
        case '*': c = `Math.imul(${x},${y})`; break;
        case '/': c = `$di(${x},${y})`; break; case '%': c = `$mi(${x},${y})`; break;
        case '&': case '|': case '^': c = `(${x}${op}${y})`; break;
      }
    }
    return fold(R(c, ct), [a, b]);
  }
  function compare(op, a, b, tok) {
    const at = rvalT(a.t), bt = rvalT(b.t);
    let x, y;
    if (isPtr(at) || isPtr(bt)) {
      if (!(isPtr(at) || isInt(at)) || !(isPtr(bt) || isInt(bt))) err(`invalid comparison ('${tname(a.t)}' and '${tname(b.t)}')`, tok);
      x = isPtr(at) ? a.c : conv(a, T.ulong).cst !== undefined ? lit(Number(conv(a, T.ulong).cst)) : `Number(${conv(a, T.ulong).c})`;
      y = isPtr(bt) ? b.c : conv(b, T.ulong).cst !== undefined ? lit(Number(conv(b, T.ulong).cst)) : `Number(${conv(b, T.ulong).c})`;
    } else {
      if (!isArith(at) || !isArith(bt)) err(`invalid operands to '${op}'`, tok);
      const ct = usual(at, bt); x = conv(a, ct, tok).c; y = conv(b, ct, tok).c;
    }
    const jop = op === '==' ? '===' : op === '!=' ? '!==' : op;
    return fold(R(`(${x}${jop}${y})`, T.int, { bool: true }), [a, b]);
  }

  function lvalOf(x, tok) { if (!x.lv) err('this expression cannot be assigned or have its address taken', tok); return x.lv; }
  function readLv(lv, t) { return lv.reg ? lv.reg : (t.k === 'arr' || isAgg(t)) ? lv.addr : load(t, lv.addr); }
  function writeLv(lv, t, v) { return lv.reg ? `(${lv.reg}=${v})` : store(t, lv.addr, v); }

  function assign(e, discard) {
    const a = expr(e.a), t = a.t, lv = lvalOf(a, e.tok);
    if (t.k === 'arr') err('an array cannot be assigned', e.tok);
    if (lv.ro) err(`'${lv.ro}' cannot be changed`, e.tok);
    const b = expr(e.b);
    if (e.op === '=') {
      if (isAgg(t)) { if (!aggEq(b.t, t)) err(`cannot assign '${tname(b.t)}' to '${tname(t)}'`, e.tok); return R(`$cpy(${lv.addr},${b.c},${t.sz})`, t, { lv: { addr: lv.addr } }); }
      checkAssign(t, b, e.tok);
      return R(writeLv(lv, t, conv(b, t, e.tok).c), t);
    }
    const op = e.op.slice(0, -1);
    if (lv.reg) { const r = arith(op, R(lv.reg, t), b, e.tok); return R(`(${lv.reg}=${conv(r, t, e.tok).c})`, t); }
    const ta = tmp(); const cur = R(load(t, ta), t);
    const r = arith(op, cur, b, e.tok);
    return R(`(${ta}=${lv.addr},${store(t, ta, conv(r, t, e.tok).c)})`, t);
  }
  function checkAssign(t, b, tok) {
    const bt = rvalT(b.t);
    if (isPtr(t) && isInt(bt) && !isNullConst(b)) err(`assigning an integer to a pointer ('${tname(t)}' from '${tname(b.t)}') needs a cast`, tok);
    if (isInt(t) && isPtr(bt)) err(`assigning a pointer to an integer ('${tname(t)}' from '${tname(b.t)}') needs a cast`, tok);
    if (isFl(t) && isPtr(bt) || isPtr(t) && isFl(bt)) err(`incompatible types ('${tname(t)}' and '${tname(b.t)}')`, tok);
    if (isAgg(bt) && !isAgg(t)) err(`cannot assign '${tname(b.t)}' to '${tname(t)}'`, tok);
  }
  function incdec(e, post, discard) {
    const a = expr(e.a), t = a.t, lv = lvalOf(a, e.tok);
    if (!isScalar(t)) err(`'${e.op}' needs a number or a pointer`, e.tok);
    const one = R('1', T.int, { cst: 1 }), op = e.op === '++' ? '+' : '-';
    if (lv.reg) {
      if (!post || discard) return R(`(${lv.reg}=${conv(arith(op, R(lv.reg, t), one, e.tok), t).c})`, t);
      const tv = tmp();
      return R(`(${tv}=${lv.reg},${lv.reg}=${conv(arith(op, R(tv, t), one, e.tok), t).c},${tv})`, t);
    }
    const ta = tmp();
    if (!post || discard) return R(`(${ta}=${lv.addr},${store(t, ta, conv(arith(op, R(load(t, ta), t), one, e.tok), t).c)})`, t);
    const tv = tmp();
    return R(`(${ta}=${lv.addr},${tv}=${load(t, ta)},${store(t, ta, conv(arith(op, R(tv, t), one, e.tok), t).c)},${tv})`, t);
  }

  function deref(p, tok) {
    const pt = rvalT(p.t);
    if (!isPtr(pt)) err(`cannot use '*' or '[]' on '${tname(p.t)}', it is not a pointer or array`, tok);
    const t = pt.to;
    if (t.k === 'void') err("cannot dereference a 'void *' (cast it first)", tok);
    if (t.k === 'fn') return R(p.c, t, { fnptr: true, cst: p.cst });
    if (isAgg(t) && !t.done) err(`'${tname(t)}' is incomplete here`, tok);
    const r = R(readLv({ addr: p.c }, t), t, { lv: { addr: p.c } });
    if (t.k === 'arr' || isAgg(t)) { r.cst = p.cst; }
    return r;
  }

  function callExpr(e) {
    if (e.f.k === 'id') {
      const n = e.f.name;
      if (n === '__builtin_mul_overflow' || n === '__builtin_add_overflow' || n === '__builtin_sub_overflow') {
        const [a, b, r] = e.args.map(expr); const rt = rvalT(r.t);
        if (!isPtr(rt) || !isInt(rt.to)) err(`${n} needs a pointer to an integer as third argument`, e.tok);
        const big = x => is64(rvalT(x.t)) ? val(x) : `BigInt(${val(x)})`;
        used.add('__ovf');
        return R(`$__ovf('${n[10]}',${big(a)},${big(b)},${r.c},${rt.to.sz},${rt.to.u})`, T.int);
      }
      if (n === '__builtin_expect') return conv(expr(e.args[0]), T.long);
      if (n === '__builtin_unreachable') return R('undefined', T.void);
      if (!lookup(n)) err(`function '${n}' is not declared (missing #include or prototype?)`, e.f.tok);
    }
    const f = expr(e.f);
    let ft = f.t, direct = null;
    if (ft.k === 'fn' && f.fnsym) direct = f.fnsym;
    else if (ft.k === 'fn' && f.fnptr) { }
    else if (isPtr(ft) && ft.to.k === 'fn') ft = ft.to;
    else err(`'${e.f.name || 'this'}' is not a function`, e.tok);
    if (ft.k !== 'fn') ft = ft.to;
    const ps = ft.params;
    if (!ft.old && (e.args.length < ps.length || (!ft.va && e.args.length > ps.length)))
      err(`'${direct ? direct.name : 'function'}' needs ${ps.length} argument(s), got ${e.args.length}`, e.tok);
    const args = e.args.map((a, i) => {
      const x = expr(a);
      if (i < ps.length) {
        if (isAgg(ps[i])) { if (!aggEq(x.t, ps[i])) err(`argument ${i + 1}: expected '${tname(ps[i])}', got '${tname(x.t)}'`, a.tok); return x.c; }
        checkAssign(ps[i], x, a.tok);
        return conv(x, ps[i], a.tok).c;
      }
      const xt = rvalT(x.t);
      if (isAgg(xt)) err('a struct cannot be passed to a variadic function here', a.tok);
      if (xt.k === 'fl') return conv(x, T.double).c;
      if (isInt(xt) && xt.r < 4) return conv(x, T.int).c;
      return val(x);
    });
    /* gcc evaluates the arguments from right to left; do the same when that can change the result */
    let pre = '';
    if (args.length > 1 && e.args.some(impure)) {
      const ts = args.map(() => tmp());
      pre = ts.map((t, i) => `${t}=${args[i]}`).reverse().join(',') + ',';
      for (let i = 0; i < args.length; i++) args[i] = ts[i];
    }
    let call;
    if (direct) { if (direct.builtin) { used.add(direct.name); call = `$${direct.name}(${args.join(',')})`; } else if (!direct.defined) err(`function '${direct.name}' is declared but never defined`, e.tok); else call = `${direct.js}(${args.join(',')})`; }
    else call = `$call(${f.c})(${args.join(',')})`;
    if (pre) call = `(${pre}${call})`;
    const rt = ft.ret;
    if (isAgg(rt)) { const slot = F.frame(rt.sz, rt.al); return R(`$cpy(${slot},${call},${rt.sz})`, rt, { lv: { addr: slot, ro: 'a function result' } }); }
    if (rt.k === 'void') return R(call, T.void);
    return R(call, rt);
  }

  function rootName(e) { while (e && ((e.k === 'mem' && !e.arrow) || e.k === 'idx')) e = e.a; return e && e.k === 'id' ? e.name : null; }
  function modifies(n, name) {
    if (!n || typeof n !== 'object') return false;
    if (Array.isArray(n)) return n.some(x => modifies(x, name));
    if ((n.k === 'asg' || n.k === 'pre' || n.k === 'post' || (n.k === 'un' && n.op === '&')) && rootName(n.a) === name) return true;
    if (n.k === 'decl') for (const it of n.items) if (it.name === name) return true;
    for (const k in n) if (k !== 'tok' && k !== 't' && k !== 'type' && typeof n[k] === 'object' && modifies(n[k], name)) return true;
    return false;
  }
  function impure(n) {
    if (!n || typeof n !== 'object') return false;
    if (Array.isArray(n)) return n.some(impure);
    if (n.k === 'call' || n.k === 'asg' || n.k === 'pre' || n.k === 'post') return true;
    for (const k in n) if (k !== 'tok' && k !== 't' && k !== 'type' && typeof n[k] === 'object' && impure(n[k])) return true;
    return false;
  }
  function member(e) {
    const a = expr(e.a);
    let st;
    if (e.arrow) { const pt = rvalT(a.t); if (!isPtr(pt) || !isAgg(pt.to)) err(`'->' needs a pointer to a struct, but this is '${tname(a.t)}'`, e.tok); st = pt.to; }
    else { if (!isAgg(a.t)) err(`'.' needs a struct, but this is '${tname(a.t)}'${isPtr(a.t) && isAgg(a.t.to) ? " (use '->' for a pointer)" : ''}`, e.tok); st = a.t; }
    if (!st.done) err(`'${tname(st)}' is incomplete here`, e.tok);
    const m = st.flat.find(x => x.name === e.name);
    if (!m) err(`'${tname(st)}' has no field '${e.name}'`, e.tok);
    const base = a.c;
    let addr = typeof base === 'number' ? base + m.off : m.off ? `(${base}+${m.off})` : base;
    if (a.cst !== undefined && typeof base === 'string' && /^\d+$/.test(base)) addr = +base + m.off;
    const r = R(readLv({ addr: String(addr) }, m.type), m.type, { lv: { addr: String(addr), ro: a.lv && a.lv.ro } });
    if ((m.type.k === 'arr' || isAgg(m.type)) && /^\d+$/.test(String(addr))) r.cst = +addr;
    return r;
  }

  const hasVla = t => t.k === 'arr' ? !!t.vla || hasVla(t.of) : t.k === 'ptr' ? hasVla(t.to) : false;
  function szOf(t) {
    if (t.k === 'arr') { if (t.rt) return t.rt; const e = szOf(t.of); return typeof e === 'number' ? t.sz : `(${t.n}*${e})`; }
    return t.sz;
  }
  /* gives every variable-size array in type t a JS variable with its size in bytes (code computes it) */
  function inst(t, code) {
    if (t.k === 'ptr') { const to = inst(t.to, code); return to === t.to ? t : ptr(to); }
    if (t.k === 'arr') {
      const of = inst(t.of, code);
      if (t.vla && !t.rt) {
        const n = expr(t.vla); if (!isInt(rvalT(n.t))) err('array size must be an integer', t.vla.tok);
        const v = '$vl' + (++uid); F.vars.push(v + '=0');
        code.push(`${v}=${num(n)};if(${v}<0)$bad('array size is negative');${v}*=${szOf(of)}`);
        return { k: 'arr', of, n: null, vla: t.vla, rt: v, sz: 0, al: of.al };
      }
      return of === t.of ? t : { k: 'arr', of, n: t.n, sz: 0, al: of.al };
    }
    return t;
  }
  function sizeofT(t, tok) {
    if (hasVla(t)) { const z = szOf(t); return R(`BigInt(${z})`, T.ulong); }
    if (t.k === 'fn') err('sizeof of a function', tok);
    if (isAgg(t) && !t.done) err(`sizeof of incomplete '${tname(t)}'`, tok);
    if (t.k === 'arr' && t.n == null) err('sizeof of an array of unknown size', tok);
    return R(lit(BigInt(t.sz)), T.ulong, { cst: BigInt(t.sz) });
  }

  function expr(e, discard) {
    switch (e.k) {
      case 'num': { const v = isInt(e.t) ? (is64(e.t) ? BigInt(e.v) : Number(e.v)) : e.v; return R(lit(v), e.t, { cst: v }); }
      case 'str': { const a = strLit(e.bytes); return R(String(a), arr(T.char, e.bytes.length + 1), { cst: a, lv: { addr: String(a) } }); }
      case 'func': { const b = Array.from(new TextEncoder().encode(F ? F.name : '')); const a = strLit(b); return R(String(a), arr(T.char, b.length + 1), { cst: a }); }
      case 'id': {
        const s = lookup(e.name);
        if (!s) err(`'${e.name}' is not declared`, e.tok);
        if (s.kind === 'fn') return R(String(fnId(s)), s.type, { fnsym: s, cst: fnId(s) });
        if (s.kind === 'reg') return R(s.js, s.type, { lv: { reg: s.js } });
        if (s.kind === 'vla') return R(s.js, s.type, { lv: { addr: s.js } });
        const r = R(readLv({ addr: String(s.addr) }, s.type), s.type, { lv: { addr: String(s.addr) } });
        if ((s.type.k === 'arr' || isAgg(s.type)) && typeof s.addr === 'number') r.cst = s.addr;
        return r;
      }
      case 'bin': {
        const op = e.op;
        if (op === '&&' || op === '||') { const a = expr(e.a), b = expr(e.b); return fold(R(`(${condC(a)}${op}${condC(b)})`, T.int, { bool: true }), [a, b]); }
        const a = expr(e.a), b = expr(e.b);
        if (['<', '>', '<=', '>=', '==', '!='].includes(op)) return compare(op, a, b, e.tok);
        return arith(op, a, b, e.tok);
      }
      case 'asg': return assign(e, discard);
      case 'pre': return incdec(e, false, discard);
      case 'post': return incdec(e, true, discard);
      case 'un': {
        if (e.op === '&') {
          if (e.a.k === 'un' && e.a.op === '*') { const p = expr(e.a.a); return R(p.c, rvalT(p.t), { cst: p.cst }); }
          const a = expr(e.a);
          if (a.fnsym) return R(a.c, ptr(a.t), { cst: a.cst });
          if (a.t.k === 'fn') return R(a.c, ptr(a.t), { cst: a.cst });
          const lv = lvalOf(a, e.tok);
          if (lv.reg) err('internal: address of a register variable', e.tok);
          const r = R(lv.addr, ptr(a.t)); if (/^\d+$/.test(lv.addr)) r.cst = +lv.addr; return r;
        }
        if (e.op === '*') return deref(expr(e.a), e.tok);
        const a = expr(e.a), t = rvalT(a.t);
        if (e.op === '!') { if (!isScalar(t)) err("'!' needs a number or a pointer", e.tok); return fold(R(`(!${val(a)})`, T.int, { bool: true }), [a]); }
        if (!isArith(t)) err(`'${e.op}' needs a number`, e.tok);
        const pt = promote(t), x = conv(a, pt).c;
        let c;
        if (e.op === '+') c = x;
        else if (e.op === '-') c = pt.k === 'fl' ? `(-${x})` : is64(pt) ? `BigInt.as${pt.u ? 'Uint' : 'Int'}N(${pt.sz * 8},-${x})` : pt.u ? `((-${x})>>>0)` : `((-${x})|0)`;
        else { if (pt.k === 'fl') err("'~' needs an integer", e.tok); c = is64(pt) ? (pt.u ? `BigInt.asUintN(${pt.sz * 8},~${x})` : `(~${x})`) : pt.u ? `((~${x})>>>0)` : `(~${x})`; }
        return fold(R(c, pt), [a]);
      }
      case 'cond': {
        const c = expr(e.c), a = expr(e.a), b = expr(e.b);
        const at = rvalT(a.t), bt = rvalT(b.t);
        let t;
        if (isArith(at) && isArith(bt)) t = usual(at, bt);
        else if (at.k === 'void' || bt.k === 'void') t = T.void;
        else if (isPtr(at) && (isPtr(bt) || isNullConst(b))) t = at;
        else if (isPtr(bt) && isNullConst(a)) t = bt;
        else if (isAgg(at) && aggEq(at, bt)) t = at;
        else err(`the two sides of '?:' have different types ('${tname(a.t)}' and '${tname(b.t)}')`, e.tok);
        const cv = x => t.k === 'void' ? x.c : isAgg(t) ? x.c : conv(x, t, e.tok).c;
        return fold(R(`(${condC(c)}?${cv(a)}:${cv(b)})`, t), [c, a, b]);
      }
      case 'comma': { const a = expr(e.a, true), b = expr(e.b, discard); return R(`(${a.c},${b.c})`, b.t, { uw: b.uw, bool: b.bool }); }
      case 'call': return callExpr(e);
      case 'idx': {
        const a = expr(e.a), i = expr(e.i);
        const [p, ix] = isInt(rvalT(a.t)) ? [i, a] : [a, i];
        if (!isPtr(rvalT(p.t))) err(`'[]' needs an array or a pointer, but this is '${tname(p.t)}'`, e.tok);
        if (!isInt(rvalT(ix.t))) err('array index must be an integer', e.tok);
        return deref(arith('+', p, ix, e.tok), e.tok);
      }
      case 'mem': return member(e);
      case 'cast': {
        const a = expr(e.a);
        if (e.t.k === 'void') return R(a.c, T.void);
        if (!isScalar(e.t)) err(`cannot cast to '${tname(e.t)}'`, e.tok);
        const r = conv(a, e.t, e.tok); return r;
      }
      case 'sizeof_t': return sizeofT(e.t, e.tok);
      case 'sizeof_e': { const saved = F && F.ntmp; const a = expr(e.a); return sizeofT(a.t, e.tok); }
      case 'alignof_e': { const a = expr(e.a); return R(lit(BigInt(a.t.al)), T.ulong, { cst: BigInt(a.t.al) }); }
      case 'clit': {
        let t = e.t;
        if (t.k === 'arr' && t.n == null) t = arr(t.of, countInit(t, e.init));
        if (!F) { const a = dalloc(t.sz, t.al); initTo(t, a, e.init, true, []); return R(String(a), t, { cst: a, lv: { addr: String(a) } }); }
        const slot = F.frame(t.sz, t.al), code = [];
        initTo(t, slot, e.init, false, code);
        if (isScalar(t)) return R(`(${code.join(',')},${load(t, slot)})`, t, { lv: { addr: slot } });
        return R(`(${code.join(',')},${slot})`, t, { lv: { addr: slot } });
      }
    }
    err('internal: unknown expression ' + e.k, e.tok);
  }

  /* ---- initializers ---- */
  function countInit(t, init) {
    if (init.k === 'single' && init.e.k === 'str' && isInt(t.of) && t.of.sz === 1) return init.e.bytes.length + 1;
    if (init.k === 'list' && init.items.length === 1 && init.items[0].v.k === 'single' && init.items[0].v.e.k === 'str' && isInt(t.of) && t.of.sz === 1 && !init.items[0].des.length) return init.items[0].v.e.bytes.length + 1;
    if (init.k !== 'list') err('an array needs a { } initializer', init.tok);
    const st = { max: 0 };
    fillList({ ...t, n: Infinity }, 0, init.items, 0, true, () => { }, st);
    return st.max;
  }
  /* emit(t, addr, valueResult) stores one scalar; global: write into the image if constant */
  function initTo(t, base, init, global, code) {
    const emit = (st, a, x, tok) => {
      if (global) {
        if (isAgg(st)) { if (x.cst === undefined) err('initializer of a global must be constant', tok); new Uint8Array(data.buffer).copyWithin(a - DATA_BASE, x.cst - DATA_BASE, x.cst - DATA_BASE + st.sz); return; }
        const v = conv(x, st, tok);
        if (v.cst !== undefined) writeConst(st, a, v.cst);
        else initCode.push(store(st, a, v.c));
        return;
      }
      if (isAgg(st)) { code.push(`$cpy(${a},${x.c},${st.sz})`); return; }
      code.push(store(st, a, conv(x, st, tok).c));
    };
    if (!global && (t.k === 'arr' || isAgg(t))) code.push(`$zero(${base},${t.sz})`);
    initObj(t, base, init, emit);
  }
  function initObj(t, base, init, emit) {
    if (t.k === 'arr' && isInt(t.of) && t.of.sz === 1) {
      let s = null;
      if (init.k === 'single' && init.e.k === 'str') s = init.e;
      else if (init.k === 'list' && init.items.length === 1 && !init.items[0].des.length && init.items[0].v.k === 'single' && init.items[0].v.e.k === 'str') s = init.items[0].v.e;
      if (s) { strInit(t, base, s, emit); return; }
    }
    if (init.k === 'single') {
      if (isScalar(t)) { const x = expr(init.e); checkAssign(t, x, init.tok); emit(t, base, x, init.tok); return; }
      const x = expr(init.e);
      if (isAgg(t) && aggEq(x.t, t)) { emit(t, base, x, init.tok); return; }
      err(`'${tname(t)}' needs a { } initializer`, init.tok);
    }
    if (isScalar(t)) { if (!init.items.length) return; initObj(t, base, init.items[0].v, emit); return; }
    fillList(t, base, init.items, 0, true, emit, null);
  }
  function strInit(t, base, s, emit) {
    const b = s.bytes;
    const n = t.n == null ? b.length + 1 : t.n;
    for (let i = 0; i < Math.min(n, b.length + 1); i++) { const v = i < b.length ? (t.of.u ? b[i] : (b[i] << 24 >> 24)) : 0; emit(t.of, addOff(base, i), R(String(v), T.int, { cst: v }), s.tok); }
  }
  function fillList(t, base, items, pos, braced, emit, stat) {
    const isArr = t.k === 'arr';
    const mems = isArr ? null : (t.k === 'union' ? t.mem : t.mem);
    let idx = 0;
    while (pos < items.length) {
      const it = items[pos];
      if (it.des.length) {
        if (!braced) return pos;
        const d = it.des[0];
        if (isArr) { if (d.index == null) err('use [index] = in an array initializer', d.tok); idx = d.index; }
        else { if (d.field == null) err('use .field = in a struct initializer', d.tok); idx = mems.findIndex(m => m.name === d.field); if (idx < 0) err(`no field '${d.field}' in '${tname(t)}'`, d.tok); }
        const et = isArr ? t.of : mems[idx].type, ea = isArr ? addOff(base, idx * t.of.sz) : addOff(base, mems[idx].off);
        if (it.des.length > 1) fillList(et, ea, [{ des: it.des.slice(1), v: it.v }], 0, true, emit, null);
        else { const sub = elem(et, ea, items, pos, emit, true); if (sub !== pos + 1) err('internal init', d.tok); }
        if (isArr && d.hi != null) for (let k = d.index + 1; k <= d.hi; k++) elem(t.of, addOff(base, k * t.of.sz), items, pos, emit, true);
        if (isArr && d.hi != null) idx = d.hi;
        if (stat) stat.max = Math.max(stat.max, idx + 1);
        idx++; pos++;
        continue;
      }
      if (isArr ? (t.n != null && idx >= t.n) : (idx >= mems.length || (t.k === 'union' && idx > 0))) {
        if (braced) err('too many values in the initializer', it.v.tok);
        return pos;
      }
      const et = isArr ? t.of : mems[idx].type, ea = isArr ? addOff(base, idx * t.of.sz) : addOff(base, mems[idx].off);
      pos = elem(et, ea, items, pos, emit, false);
      idx++;
      if (stat) stat.max = Math.max(stat.max, idx);
    }
    return pos;
  }
  function elem(et, ea, items, pos, emit) {
    const it = items[pos];
    if (it.v.k === 'list') { initObj(et, ea, it.v, emit); return pos + 1; }
    if (isScalar(et)) { initObj(et, ea, it.v, emit); return pos + 1; }
    if (et.k === 'arr' && isInt(et.of) && et.of.sz === 1 && it.v.e.k === 'str') { strInit(et, ea, it.v.e, emit); return pos + 1; }
    if (isAgg(et)) { const x = expr(it.v.e); if (aggEq(x.t, et)) { emit(et, ea, x, it.v.tok); return pos + 1; } return fillListX(et, ea, items, pos, emit); }
    return fillList(et, ea, items, pos, false, emit, null);
  }
  function fillListX(et, ea, items, pos, emit) { return fillList(et, ea, items, pos, false, emit, null); }

  /* ---- declarations ---- */
  function globalDecl(d) {
    for (const it of d.items) {
      if (it.typedef || it.type.k === 'fn') continue;
      let t = it.type;
      if (t.k === 'arr' && t.vla) err('a global array needs a constant size', it.tok);
      let s = globals.get(it.name);
      if (s && s.kind === 'fn') err(`'${it.name}' is declared as a function and as a variable`, it.tok);
      if (t.k === 'arr' && t.n == null && it.init) t = arr(t.of, countInit(t, it.init));
      if (s) {
        if (!sameT(s.type, t)) err(`'${it.name}' is declared again with another type`, it.tok);
        if (it.init && s.hasInit) err(`'${it.name}' is defined twice`, it.tok);
        if (it.stor === 'extern' && !it.init) continue;
        if (s.extern && !s.defined) { allocGlobal(s, t, it); }
        if (it.init) { s.hasInit = true; initGlobal(s, it); }
        continue;
      }
      s = { kind: 'mem', name: it.name, type: t };
      globals.set(it.name, s);
      if (it.stor === 'extern' && !it.init) { s.extern = true; continue; }
      allocGlobal(s, t, it);
      if (it.init) { s.hasInit = true; initGlobal(s, it); }
    }
  }
  function allocGlobal(s, t, it) {
    s.defined = true; s.type = t;
    if (isScalar(t) && !gAddr.has(it.name)) { s.kind = 'reg'; s.js = 'g_' + it.name; regGlobals.push(s); s.initv = is64(t) ? '0n' : '0'; return; }
    if (t.k === 'arr' && t.n == null) t = s.type = arr(t.of, 1);
    if (isAgg(t) && !t.done) err(`'${it.name}' has an incomplete type`, it.tok);
    s.kind = 'mem'; s.addr = dalloc(t.sz, t.al);
  }
  function initGlobal(s, it) {
    if (s.kind === 'reg') {
      const x = expr(it.init.k === 'list' ? (it.init.items[0] ? it.init.items[0].v.e : { k: 'num', v: 0n, t: T.int }) : it.init.e);
      checkAssign(s.type, x, it.tok);
      const v = conv(x, s.type, it.tok);
      if (v.cst !== undefined) s.initv = v.c; else initCode.push(`${s.js}=${v.c}`);
      return;
    }
    initTo(s.type, s.addr, it.init, true, null);
  }

  function localDecl(d, code) {
    for (const it of d.items) {
      if (it.typedef) continue;
      let t = it.type;
      if (t.k === 'fn') { declareFn(it.name, t, false, it.tok, it.stor); scopes[scopes.length - 1].set(it.name, globals.get(it.name)); continue; }
      if (it.stor === 'extern') { const g = globals.get(it.name); if (!g) err(`'${it.name}' is not defined`, it.tok); scopes[scopes.length - 1].set(it.name, g); continue; }
      if (t.k === 'arr' && t.n == null && !t.vla) { if (!it.init) err(`array '${it.name}' needs a size`, it.tok); t = arr(t.of, countInit(t, it.init)); }
      if (isAgg(t) && !t.done) err(`'${it.name}' has an incomplete type`, it.tok);
      if (it.stor === 'static') {
        const s = { kind: 'mem', name: it.name, type: t };
        if (isScalar(t) && !F.addr.has(it.name)) { s.kind = 'reg'; s.js = 'g' + (++uid) + '_' + it.name; s.initv = is64(t) ? '0n' : '0'; regGlobals.push(s); scopes[scopes.length - 1].set(it.name, s); if (it.init) { const sv = F; const v = conv(expr(it.init.k === 'list' ? it.init.items[0].v.e : it.init.e), t, it.tok); if (v.cst === undefined) err('a static variable needs a constant initializer', it.tok); s.initv = v.c; } continue; }
        s.addr = dalloc(t.sz, t.al); scopes[scopes.length - 1].set(it.name, s);
        if (it.init) initTo(t, s.addr, it.init, true, null);
        continue;
      }
      if (hasVla(t)) {
        t = inst(t, code);
        if (t.k === 'arr') {
          const js = 'v' + (++uid) + '_' + it.name; F.vars.push(`${js}=0`); F.vla = true;
          code.push(`${js}=SP;SP+=(${szOf(t)}+15)&~15;if(SP>$SL)$so()`);
          scopes[scopes.length - 1].set(it.name, { kind: 'vla', js, type: t });
          if (it.init) err('a variable-size array cannot have an initializer', it.tok);
          continue;
        }
      }
      if (isScalar(t) && !F.addr.has(it.name)) {
        const js = 'v' + (++uid) + '_' + it.name;
        F.vars.push(`${js}=${is64(t) ? '0n' : '0'}`);
        const s = { kind: 'reg', js, type: t };
        if (it.init) {
          let ie = it.init.k === 'list' ? (it.init.items.length ? it.init.items[0].v : null) : it.init;
          scopes[scopes.length - 1].set(it.name, s);
          if (ie) { if (ie.k === 'list') ie = ie.items[0].v; const x = expr(ie.e); checkAssign(t, x, it.tok); code.push(`${js}=${conv(x, t, it.tok).c}`); }
          else code.push(`${js}=${is64(t) ? '0n' : '0'}`);
        } else scopes[scopes.length - 1].set(it.name, s);
        continue;
      }
      const slot = F.frame(t.sz, t.al);
      const s = { kind: 'mem', addr: slot, type: t };
      scopes[scopes.length - 1].set(it.name, s);
      if (it.init) initTo(t, slot, it.init, false, code);
    }
  }

  /* ---- statements ---- */
  function stmt(s, o) {
    switch (s.k) {
      case 'empty': return;
      case 'expr': { const e = expr(s.e, true); o.push(e.c + ';'); return; }
      case 'decl': { const code = []; localDecl(s, code); if (code.length) o.push(code.join(';') + ';'); return; }
      case 'block': {
        scopes.push(new Map());
        const vla = s.items.some(x => x.k === 'decl' && x.items.some(it => it.type && it.type.k === 'arr' && hasVla(it.type)));
        if (vla) { const sb = '$sb' + (++uid); F.vars.push(sb + '=0'); o.push(`${sb}=SP;try{`); s.items.forEach(x => stmt(x, o)); o.push(`}finally{SP=${sb};}`); }
        else { o.push('{'); s.items.forEach(x => stmt(x, o)); o.push('}'); }
        scopes.pop(); return;
      }
      case 'if': { o.push(`if(${condC(expr(s.c))}){`); stmt(s.a, o); if (s.b) { o.push('}else{'); stmt(s.b, o); } o.push('}'); return; }
      case 'while': { const c = expr(s.c); o.push(`while(${condC(c)}){`); F.loops++; stmt(s.body, o); F.loops--; o.push('}'); return; }
      case 'do': { o.push('do{'); F.loops++; stmt(s.body, o); F.loops--; o.push(`}while(${condC(expr(s.c))});`); return; }
      case 'for': {
        scopes.push(new Map()); o.push('{');
        if (s.init) stmt(s.init, o);
        const c = s.c ? condC(expr(s.c)) : '';
        const inc = s.inc ? expr(s.inc, true).c : '';
        o.push(`for(;${c};${inc}){`); F.loops++; stmt(s.body, o); F.loops--; o.push('}}');
        scopes.pop(); return;
      }
      case 'ret': {
        const rt = F.ret;
        if (!s.e) { o.push(F.hasFrame ? 'return void(SP=fp);' : 'return;'); return; }
        const x = expr(s.e);
        if (rt.k === 'void') { o.push(`${x.c};` + (F.hasFrame ? 'return void(SP=fp);' : 'return;')); return; }
        let v;
        if (isAgg(rt)) { if (!aggEq(x.t, rt)) err(`return type is '${tname(rt)}', not '${tname(x.t)}'`, s.tok); v = x.c; }
        else { checkAssign(rt, x, s.tok); v = conv(x, rt, s.tok).c; }
        o.push(F.hasFrame ? `return ($r=${v},SP=fp,$r);` : `return ${v};`);
        return;
      }
      case 'break': if (!F.loops && !F.sw) err("'break' outside a loop or switch", s.tok); o.push('break;'); return;
      case 'cont': if (!F.loops) err("'continue' outside a loop", s.tok); o.push('continue;'); return;
      case 'label': stmt(s.s, o); return;
      case 'switch': {
        const e = expr(s.e); const et = promote(rvalT(e.t)); if (!isInt(et)) err('switch needs an integer', s.tok);
        o.push(`switch(${conv(e, et).c}){`);
        F.sw++;
        const body = s.body.k === 'block' ? s.body.items : [s.body];
        scopes.push(new Map());
        const seen = new Set();
        for (let it of body) {
          while (it.k === 'case' || it.k === 'default') {
            if (it.k === 'default') { if (seen.has('d')) err("two 'default' labels", it.tok); seen.add('d'); o.push('default:'); }
            else {
              const lo = it.v, hi = it.hi != null ? it.hi : it.v;
              if (hi - lo > 1000n) err('case range too large', it.tok);
              for (let v = lo; v <= hi; v++) {
                const cv = conv(R(lit(v), T.llong, { cst: v }), et).c;
                if (seen.has(cv)) err(`duplicate case value ${v}`, it.tok); seen.add(cv);
                o.push(`case ${cv}:`);
              }
            }
            it = it.s;
          }
          if (it.k === 'decl') { const code = []; localDecl(it, code); if (code.length) o.push(code.join(';') + ';'); }
          else stmt(it, o);
        }
        scopes.pop(); F.sw--;
        o.push('}'); return;
      }
      case 'case': case 'default': err(`'${s.k}' outside a switch (or inside a nested block of it)`, s.tok);
    }
    err('internal: unknown statement ' + s.k, s.tok);
  }

  /* ---- top level ---- */
  const anyAggRet = [...globals.values()].some(g => g.kind === 'fn' && isAgg(g.type.ret));
  /* does the function need a stack frame (memory for arrays, structs, &x)? decided before code is made, so 'return' can restore it */
  function needsFrame(d) {
    const addr = addrNames(d.body, new Set());
    if (d.type.params.some((pt, i) => (isAgg(pt) && d.pnames[i] && modifies(d.body, d.pnames[i])) || hasVla(pt) || (d.pnames[i] && addr.has(d.pnames[i])))) return true;
    let need = false;
    const walk = n => {
      if (need || !n || typeof n !== 'object') return;
      if (Array.isArray(n)) { n.forEach(walk); return; }
      if (n.k === 'decl' && n.local) for (const it of n.items) if (!it.typedef && it.stor !== 'static' && it.stor !== 'extern' && it.type.k !== 'fn' && (!isScalar(it.type) || addr.has(it.name) || hasVla(it.type))) need = true;
      if (n.k === 'clit') need = true;
      if (n.k === 'call') { if (n.f.k === 'id') { const g = globals.get(n.f.name); if (g && g.kind === 'fn' && isAgg(g.type.ret)) need = true; } else if (anyAggRet) need = true; }
      for (const k in n) if (k !== 'tok' && k !== 't' && k !== 'type' && typeof n[k] === 'object') walk(n[k]);
    };
    walk(d.body);
    return need;
  }
  const fnCode = [];
  for (const d of ast) {
    if (d.k === 'fndef') fnCode.push(realFn(d, needsFrame(d)));
    else globalDecl(d);
  }
  function realFn(d, forceFrame) {
    const sym = globals.get(d.name), ft = sym.type;
    const addr = addrNames(d.body, new Set());
    F = { name: d.name, ret: ft.ret, ntmp: 0, vars: [], addr, loops: 0, sw: 0, fsize: 0, hasFrame: forceFrame, vla: false };
    F.frame = (sz, al) => { al = Math.max(al, 8); F.fsize = Math.ceil(F.fsize / al) * al; const o = F.fsize; F.fsize += Math.max(sz, 1); return `(fp+${o})`; };
    const ps = [], pre = [];
    scopes.push(new Map());
    ft.params.forEach((pt, i) => {
      const n = d.pnames[i]; const js = 'p' + i + (n ? '_' + n : '');
      ps.push(js);
      if (!n) return;
      if (isAgg(pt)) {
        /* a struct parameter that the function never changes can use the caller's copy */
        if (!modifies(d.body, n)) { scopes[scopes.length - 1].set(n, { kind: 'mem', addr: js, type: pt }); return; }
        const slot = F.frame(pt.sz, pt.al); pre.push(`$cpy(${slot},${js},${pt.sz})`); scopes[scopes.length - 1].set(n, { kind: 'mem', addr: slot, type: pt });
      }
      else if (addr.has(n)) { const slot = F.frame(pt.sz, pt.al); pre.push(store(pt, slot, js)); scopes[scopes.length - 1].set(n, { kind: 'mem', addr: slot, type: pt }); }
      else scopes[scopes.length - 1].set(n, { kind: 'reg', js, type: pt });
    });
    for (const [n, sy] of scopes[scopes.length - 1]) if (hasVla(sy.type)) sy.type = inst(sy.type, pre);
    const o = [];
    d.body.items.forEach(x => stmt(x, o));
    scopes.pop();
    if (F.fsize && !forceFrame) err('internal: stack frame needed', d.tok);
    const lines = [`function ${sym.js}(${ps.join(',')}){`];
    const decl = F.vars.slice(); for (let i = 1; i <= F.ntmp; i++) decl.push('$t' + i); if (forceFrame) decl.push('$r');
    if (decl.length) lines.push('let ' + decl.join(',') + ';');
    if (forceFrame) lines.push(`const fp=SP;SP=fp+${Math.ceil(F.fsize / 16) * 16};if(SP>$SL)$so();`);
    if (pre.length) lines.push(pre.join(';') + ';');
    lines.push(o.join('\n'));
    const tail = d.name === 'main' && ft.ret.k === 'int' ? 'return 0;' : ft.ret.k === 'void' ? '' : `return ${is64(ft.ret) ? '0n' : '0'};`;
    lines.push((forceFrame ? 'SP=fp;' : '') + tail + '}');
    F = null;
    return lines.join('\n');
  }

  const main = globals.get('main');
  if (!main || main.kind !== 'fn' || !main.defined) err("the program has no 'main' function", { file, line: 1 });
  for (const [n, s] of globals) if (s.kind === 'mem' && s.extern && !s.defined && s.usedFlag) err(`'${n}' is declared extern but never defined`, { file, line: 1 });

  const useList = [...used].filter(n => n !== '__ovf');
  const js = ['"use strict";',
    'const {I8,U8,I16,U16,I32,U32,B64,BU64,F32,F64}=$rt.M;',
    'const {$di,$mi,$du,$mu,$dl,$ml,$d2b,$cpy,$zero,$so,$bad,$__ovf,$ld128,$st128}=$rt.H;',
    'let SP=$rt.SP0;const $SL=$rt.SL;',
    useList.length ? `const {${useList.map(n => `${n}:$${n}`).join(',')}}=$rt.F;` : '',
    regGlobals.length ? 'let ' + regGlobals.map(s => `${s.js}=${s.initv}`).join(',') + ';' : '',
    'const $FT=[null' + FT.map(s => ',' + (s.builtin ? '$' + s.name : s.defined ? s.js : 'null')).join('') + '];',
    'function $call(p){const f=$FT[p];if(!f)$bad("call through a bad function pointer");return f;}',
    fnCode.join('\n'),
    `return {main:${main.js},init:function(){${initCode.join(';')}},FT:$FT,nparams:${main.type.params.length},setSP:function(v){SP=v;},getSP:function(){return SP;}};`].join('\n');
  for (const n of useList) if (!FT.some(s => s.name === n)) { }
  FT.forEach(s => { if (s.builtin) used.add(s.name); });
  return { js, data: data.slice(0, dataLen), dataBase: DATA_BASE, dataEnd: DATA_BASE + dataLen, used: [...used] };
}
CC.gen = gen;
})(globalThis);
