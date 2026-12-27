/* DSA-in-C book: parser of the in-browser C compiler. Builds the syntax tree and the types.
   Plain JavaScript, no library. MIT License. */
(function (G) {
'use strict';
const CC = G.CC = G.CC || {};
const CError = CC.CError;

/* ---------------- types ---------------- */
const I = (n, sz, u, r) => ({ k: 'int', n, sz, al: sz, u, r });
const T = {
  void: { k: 'void', sz: 1, al: 1 },
  bool: I('bool', 1, true, 1), char: I('char', 1, false, 2), schar: I('schar', 1, false, 2), uchar: I('uchar', 1, true, 2),
  short: I('short', 2, false, 3), ushort: I('ushort', 2, true, 3), int: I('int', 4, false, 4), uint: I('uint', 4, true, 4),
  long: I('long', 8, false, 5), ulong: I('ulong', 8, true, 5), llong: I('llong', 8, false, 6), ullong: I('ullong', 8, true, 6), i128: I('i128', 16, false, 7), u128: I('u128', 16, true, 7),
  float: { k: 'fl', n: 'float', sz: 4, al: 4 }, double: { k: 'fl', n: 'double', sz: 8, al: 8 }, ldouble: { k: 'fl', n: 'double', sz: 16, al: 16, ld: true },
};
const ptr = to => ({ k: 'ptr', to, sz: 8, al: 8 });
const arr = (of, n, vla) => ({ k: 'arr', of, n, vla, sz: n != null ? of.sz * n : 0, al: of.al });
const fnT = (ret, params, va, old) => ({ k: 'fn', ret, params, va, old, sz: 1, al: 1 });
const isInt = t => t.k === 'int', isFl = t => t.k === 'fl', isArith = t => t.k === 'int' || t.k === 'fl';
const isPtr = t => t.k === 'ptr', isAgg = t => t.k === 'struct' || t.k === 'union', isScalar = t => isArith(t) || isPtr(t);
const is64 = t => t.k === 'int' && t.sz >= 8;
function tname(t) {
  if (!t) return '?';
  if (t.k === 'int') return { bool: '_Bool', char: 'char', schar: 'signed char', uchar: 'unsigned char', short: 'short', ushort: 'unsigned short', int: 'int', uint: 'unsigned int', long: 'long', ulong: 'unsigned long', llong: 'long long', ullong: 'unsigned long long', i128: '__int128', u128: 'unsigned __int128' }[t.n];
  if (t.k === 'fl') return t.ld ? 'long double' : t.n;
  if (t.k === 'void') return 'void';
  if (t.k === 'ptr') return t.to.k === 'fn' ? tname(t.to.ret) + ' (*)(' + t.to.params.map(tname).join(', ') + ')' : tname(t.to) + ' *';
  if (t.k === 'arr') return tname(t.of) + '[' + (t.n != null ? t.n : '') + ']';
  if (t.k === 'fn') return tname(t.ret) + ' (' + t.params.map(tname).join(', ') + ')';
  return t.k + ' ' + (t.tag || '(anonymous)');
}
Object.assign(CC, { T, ptr, arr, fnT, isInt, isFl, isArith, isPtr, isAgg, isScalar, is64, tname });

function layout(st, toks) {
  let off = 0, al = 1;
  for (const m of st.mem) {
    if (m.type.k === 'arr' && m.type.n == null && st.k === 'struct') { m.off = Math.ceil(off / m.type.al) * m.type.al; al = Math.max(al, m.type.al); continue; }
    if (m.type.k === 'fn' || (m.type.sz === 0 && m.type.k !== 'arr') || (isAgg(m.type) && !m.type.done)) throw new CError(`field '${m.name}' has an incomplete type`, toks);
    al = Math.max(al, m.type.al);
    if (st.k === 'union') { m.off = 0; off = Math.max(off, m.type.sz); }
    else { off = Math.ceil(off / m.type.al) * m.type.al; m.off = off; off += m.type.sz; }
  }
  st.sz = Math.ceil(off / al) * al; st.al = al; st.done = true;
  /* anonymous struct/union members are flattened */
  const flat = [];
  for (const m of st.mem) {
    if (m.name == null && isAgg(m.type)) for (const x of m.type.flat) flat.push({ name: x.name, type: x.type, off: m.off + x.off });
    else flat.push(m);
  }
  st.flat = flat;
}

/* ---------------- parser ---------------- */
function parse(toks) {
  let p = 0;
  const EOF = { k: 'eof', v: '<end of file>', line: toks.length ? toks[toks.length - 1].line : 1, file: toks.length ? toks[toks.length - 1].file : '' };
  const peek = (o = 0) => toks[p + o] || EOF;
  const next = () => toks[p++] || EOF;
  const is = (v, o = 0) => { const t = peek(o); return (t.k === 'p' || t.k === 'id') && t.v === v; };
  const accept = v => { if (is(v)) { p++; return true; } return false; };
  const expect = (v, what) => { if (!is(v)) throw new CError(`expected '${v}'${what ? ' ' + what : ''} but found '${peek().v}'`, peek()); return next(); };
  const err = (m, t) => { throw new CError(m, t || peek()); };

  const scopes = [new Map()], tags = [new Map()];
  const push = () => { scopes.push(new Map()); tags.push(new Map()); }, pop = () => { scopes.pop(); tags.pop(); };
  const look = n => { for (let i = scopes.length - 1; i >= 0; i--) if (scopes[i].has(n)) return scopes[i].get(n); return null; };
  const lookTag = n => { for (let i = tags.length - 1; i >= 0; i--) if (tags[i].has(n)) return tags[i].get(n); return null; };
  const isTypedef = t => t.k === 'id' && look(t.v) && look(t.v).kind === 'typedef';
  const declare = (n, info) => scopes[scopes.length - 1].set(n, info);

  const SPEC = new Set(['void', 'char', 'short', 'int', 'long', 'float', 'double', 'signed', 'unsigned', '_Bool', 'struct', 'union', 'enum', '__signed__', '__int128']);
  const QUAL = new Set(['const', 'volatile', 'restrict', '__restrict', '__restrict__', '_Atomic', '__const', '__volatile__']);
  const STOR = new Set(['typedef', 'extern', 'static', 'auto', 'register', 'inline', '__inline', '__inline__', '_Noreturn', '__extension__', '_Thread_local']);
  const isTypeStart = t => t.k === 'id' && (SPEC.has(t.v) || QUAL.has(t.v) || STOR.has(t.v) || t.v === '__attribute__' || t.v === '_Alignas' || t.v === 'typeof' || t.v === '__typeof__' || isTypedef(t));

  function skipAttr() {
    while (is('__attribute__') || is('__asm__') || is('asm') || is('_Alignas')) {
      next(); expect('('); let l = 1; while (l && peek().k !== 'eof') { const t = next(); if (t.v === '(') l++; else if (t.v === ')') l--; }
    }
  }
  function quals() { while (QUAL.has(peek().v) || is('__attribute__')) { if (is('__attribute__')) skipAttr(); else next(); } }

  function declSpec(allowStorage = true) {
    const start = peek(); let stor = null, base = null, sign = null, longs = 0, short = false, cnt = 0, inline = false;
    for (;;) {
      const t = peek();
      if (t.k !== 'id') break;
      if (STOR.has(t.v)) { if (!allowStorage) err(`'${t.v}' is not allowed here`); next(); if (t.v === 'inline' || t.v.startsWith('__inline') || t.v === '_Noreturn' || t.v === '__extension__') inline = true; else stor = t.v; continue; }
      if (QUAL.has(t.v)) { next(); continue; }
      if (t.v === '__attribute__' || t.v === '_Alignas') { skipAttr(); continue; }
      if (t.v === 'signed' || t.v === '__signed__') { next(); sign = 's'; cnt++; continue; }
      if (t.v === 'unsigned') { next(); sign = 'u'; cnt++; continue; }
      if (t.v === 'long') { next(); longs++; cnt++; continue; }
      if (t.v === 'short') { next(); short = true; cnt++; continue; }
      if (['void', 'char', 'int', 'float', 'double', '_Bool', '__int128'].includes(t.v)) { if (base) err(`two types in one declaration ('${base}' and '${t.v}')`); next(); base = t.v; cnt++; continue; }
      if (t.v === 'struct' || t.v === 'union') { if (base) err('two types in one declaration'); next(); base = structSpec(t.v, t); cnt++; continue; }
      if (t.v === 'enum') { if (base) err('two types in one declaration'); next(); base = enumSpec(t); cnt++; continue; }
      if (t.v === 'typeof' || t.v === '__typeof__') { next(); expect('('); let ty; if (isTypeStart(peek())) ty = typeName(); else ty = { typeofExpr: expr() }; expect(')'); base = ty; cnt++; continue; }
      if (!cnt && isTypedef(t)) { next(); base = look(t.v).type; cnt++; continue; }
      break;
    }
    if (!cnt) { if (stor || inline) base = 'int'; else return null; }
    let type;
    if (base && typeof base === 'object') type = base;
    else if (base === 'void') type = T.void;
    else if (base === '_Bool') type = T.bool;
    else if (base === '__int128') type = sign === 'u' ? T.u128 : T.i128;
    else if (base === 'char') type = sign === 'u' ? T.uchar : sign === 's' ? T.schar : T.char;
    else if (base === 'float') type = T.float;
    else if (base === 'double') type = longs ? T.ldouble : T.double;
    else if (short) type = sign === 'u' ? T.ushort : T.short;
    else if (longs >= 2) type = sign === 'u' ? T.ullong : T.llong;
    else if (longs === 1) type = sign === 'u' ? T.ulong : T.long;
    else type = sign === 'u' ? T.uint : T.int;
    return { stor, type, tok: start };
  }

  function structSpec(kw, at) {
    skipAttr();
    let tag = null;
    if (peek().k === 'id' && !is('{')) tag = next().v;
    skipAttr();
    if (!is('{')) {
      if (!tag) err(`${kw} needs a name or a body`);
      let st = lookTag(tag);
      if (!st || (is(';') && tags[tags.length - 1].get(tag) !== st && peek(-1) && false)) { st = { k: kw, tag, mem: [], sz: 0, al: 1, done: false }; tags[0 === tags.length - 1 ? 0 : tags.length - 1].set(tag, st); }
      if (st.k !== kw) err(`'${tag}' was declared as ${st.k}, not ${kw}`, at);
      return st;
    }
    let st = tag ? tags[tags.length - 1].get(tag) : null;
    if (st && st.done) err(`${kw} '${tag}' is defined twice`, at);
    if (!st) { st = { k: kw, tag, mem: [], sz: 0, al: 1, done: false }; if (tag) tags[tags.length - 1].set(tag, st); }
    expect('{');
    while (!accept('}')) {
      if (is('_Static_assert')) { staticAssert(); continue; }
      const ds = declSpec(false); if (!ds) err(`expected a field type in ${kw} '${tag || ''}' but found '${peek().v}'`);
      if (accept(';')) { if (isAgg(ds.type) && !ds.type.tag) st.mem.push({ name: null, type: ds.type }); continue; }
      do {
        const d = declarator(false);
        if (is(':')) err('bit-fields are not supported by the browser compiler');
        if (st.mem.some(m => m.name === d.name)) err(`field '${d.name}' appears twice`);
        st.mem.push({ name: d.name, type: d.apply(ds.type), tok: d.tok });
        skipAttr();
      } while (accept(','));
      expect(';', 'after a field');
    }
    skipAttr();
    layout(st, at);
    return st;
  }

  function enumSpec(at) {
    let tag = null;
    if (peek().k === 'id' && !is('{')) tag = next().v;
    if (accept('{')) {
      let v = 0;
      while (!accept('}')) {
        const n = next(); if (n.k !== 'id') err('expected an enum name', n);
        if (accept('=')) v = Number(constInt(assign()));
        declare(n.v, { kind: 'enumc', value: v });
        v++;
        if (!accept(',')) { expect('}'); break; }
      }
      if (tag) tags[tags.length - 1].set(tag, { k: 'enum' });
    } else if (!tag) err('enum needs a name or a body', at);
    return T.int;
  }

  function nestedDecl() {
    const t = peek(1);
    if (t.v === '*' || t.v === '(' || t.v === '[' || t.v === '^') return true;
    if (t.k === 'id' && !isTypeStart(t)) return true;
    return false;
  }
  /* Returns { name, tok, apply(baseType) -> type, params: [names] for a function } */
  function declarator(abstract) {
    let ptrs = 0;
    skipAttr();
    while (accept('*')) { ptrs++; quals(); }
    let inner = null, name = null, tok = peek();
    if (is('(') && nestedDecl()) { next(); inner = declarator(abstract); expect(')'); }
    else if (peek().k === 'id' && !is('__attribute__') && (!isTypeStart(peek()) || (abstract !== 'only' && isTypedef(peek()) && !is('(', 1) && !is(')', 1) && !is(',', 1) || (abstract !== 'only' && isTypedef(peek()) && !abstract)))) { if (abstract === 'only') err('a name is not allowed here'); tok = peek(); name = next().v; }
    else if (!abstract) err(`expected a name but found '${peek().v}'`);
    const sufs = [];
    for (;;) {
      if (accept('[')) {
        while (is('static') || QUAL.has(peek().v)) next();
        if (accept(']')) { sufs.push({ arr: true, n: null }); continue; }
        const e = assign(); expect(']');
        const c = tryConst(e);
        if (c == null) sufs.push({ arr: true, n: null, vla: e });
        else { if (c < 0) err('array size is negative', tok); sufs.push({ arr: true, n: Number(c) }); }
      } else if (is('(')) { next(); sufs.push(params()); }
      else break;
    }
    skipAttr();
    const apply = base => {
      let t = base;
      for (let i = 0; i < ptrs; i++) t = ptr(t);
      for (let j = sufs.length - 1; j >= 0; j--) {
        const s = sufs[j];
        if (s.arr) { if (t.k === 'fn') err('array of functions is not allowed', tok); t = arr(t, s.n, s.vla); }
        else { if (t.k === 'arr' || t.k === 'fn') err('a function cannot return an array or a function', tok); t = fnT(t, s.types, s.va, s.old); }
      }
      return inner ? inner.apply(t) : t;
    };
    return { name: inner ? inner.name : name, tok: inner ? inner.tok : tok, apply, params: inner ? inner.params : (sufs[0] && !sufs[0].arr ? sufs[0] : null) };
  }
  function params() {
    const types = [], names = [], toksP = []; let va = false;
    if (accept(')')) return { types, names, va: false, old: true, toks: toksP };
    if (is('void') && is(')', 1)) { next(); next(); return { types, names, va: false, toks: toksP }; }
    push();
    do {
      if (accept('...')) { va = true; break; }
      const ds = declSpec(); if (!ds) err(`expected a parameter type but found '${peek().v}'`);
      const d = declarator(true);
      let t = d.apply(ds.type);
      if (t.k === 'arr') t = ptr(t.of);
      if (t.k === 'fn') t = ptr(t);
      types.push(t); names.push(d.name); toksP.push(d.tok);
    } while (accept(','));
    pop();
    expect(')', 'after the parameters');
    return { types, names, va, toks: toksP };
  }
  function typeName() {
    const ds = declSpec(false); if (!ds) err(`expected a type but found '${peek().v}'`);
    const d = declarator('only');
    return d.apply(ds.type);
  }
  function staticAssert() {
    const t = next(); expect('('); const e = assign(); let msg = '';
    if (accept(',')) msg = next().v; expect(')'); accept(';');
    const v = tryConst(e); if (v != null && !v) throw new CError('static assertion failed: ' + msg, t);
  }

  /* -------- constant integer expressions (array sizes, enum values, case labels) -------- */
  function tryConst(e) { try { return constInt(e); } catch (x) { if (x instanceof CError) return null; throw x; } }
  function constInt(e) {
    const r = ev(e); if (typeof r !== 'bigint') throw new CError('not an integer constant', e.tok); return r;
  }
  function ev(e) {
    switch (e.k) {
      case 'num': if (isInt(e.t)) return BigInt(e.v); throw new CError('not an integer constant', e.tok);
      case 'un': { const a = ev(e.a); if (e.op === '-') return -a; if (e.op === '+') return a; if (e.op === '~') return ~a; if (e.op === '!') return a ? 0n : 1n; break; }
      case 'bin': {
        const a = ev(e.a);
        if (e.op === '&&') return a && ev(e.b) ? 1n : 0n; if (e.op === '||') return a || ev(e.b) ? 1n : 0n;
        const b = ev(e.b);
        switch (e.op) {
          case '+': return a + b; case '-': return a - b; case '*': return a * b;
          case '/': if (!b) break; return a / b; case '%': if (!b) break; return a % b;
          case '<<': return a << b; case '>>': return a >> b; case '&': return a & b; case '|': return a | b; case '^': return a ^ b;
          case '<': return BigInt(a < b); case '>': return BigInt(a > b); case '<=': return BigInt(a <= b); case '>=': return BigInt(a >= b); case '==': return BigInt(a === b); case '!=': return BigInt(a !== b);
        }
        break;
      }
      case 'cond': return ev(e.c) ? ev(e.a) : ev(e.b);
      case 'cast': if (isInt(e.t)) { const v = ev(e.a); return e.t.u ? BigInt.asUintN(e.t.sz * 8, v) : BigInt.asIntN(e.t.sz * 8, v); } break;
      case 'sizeof_t': if (e.t.sz && !(e.t.k === 'arr' && e.t.n == null)) return BigInt(e.t.sz); break;
      case 'comma': ev(e.a); return ev(e.b);
    }
    throw new CError('not an integer constant', e.tok);
  }

  /* -------- expressions -------- */
  function numLit(t) {
    let s = t.v.toLowerCase();
    const isF = !/^0x/.test(s) && /[.e]/.test(s) || /^0x.*p/.test(s) || (!/^0x/.test(s) && /f$/.test(s) && /[.e]/.test(s));
    if (isF) {
      let ty = T.double; if (/f$/.test(s)) { ty = T.float; s = s.slice(0, -1); } else if (/l$/.test(s)) { ty = T.ldouble; s = s.slice(0, -1); }
      let v;
      if (/^0x/.test(s)) { const m = s.match(/^0x([0-9a-f]*)\.?([0-9a-f]*)p([+-]?\d+)$/); if (!m) err(`invalid number '${t.v}'`, t); v = (parseInt(m[1] || '0', 16) + (m[2] ? parseInt(m[2], 16) / 16 ** m[2].length : 0)) * 2 ** +m[3]; }
      else { v = Number(s); if (isNaN(v)) err(`invalid number '${t.v}'`, t); }
      if (ty === T.float) v = Math.fround(v);
      return { k: 'num', v, t: ty, tok: t };
    }
    const m = s.match(/^(0x[0-9a-f]+|0b[01]+|0[0-7]*|[1-9][0-9]*)(u|l|ul|lu|ll|ull|llu)?$/);
    if (!m) err(`invalid number '${t.v}'`, t);
    const dec = !/^0/.test(m[1]) || m[1] === '0';
    let v = /^0[0-7]/.test(m[1]) ? BigInt('0o' + m[1].slice(1)) : BigInt(m[1]);
    const suf = m[2] || '', u = suf.includes('u'), l = (suf.match(/l/g) || []).length;
    const cands = [];
    if (!l) { cands.push(T.int); if (u || !dec) cands.push(T.uint); }
    if (l <= 1) { cands.push(T.long); if (u || !dec) cands.push(T.ulong); }
    cands.push(T.llong); if (u || !dec) cands.push(T.ullong);
    if (dec && !u) cands.push(T.ullong);
    let ty = null;
    for (const c of cands) { if (u && !c.u) continue; const max = c.sz === 8 ? (c.u ? 2n ** 64n - 1n : 2n ** 63n - 1n) : (c.u ? 2n ** 32n - 1n : 2n ** 31n - 1n); if (v <= max) { ty = c; break; } }
    if (!ty) err(`number '${t.v}' is too large`, t);
    return { k: 'num', v: v, t: ty, tok: t };
  }

  function primary() {
    const t = next();
    if (t.k === 'num') return numLit(t);
    if (t.k === 'chr') { const b = CC.unescape(t.v, t); if (b.length !== 1) { if (!b.length) err('empty character constant', t); } let v = b.length === 1 ? (b[0] << 24 >> 24) : b.reduce((a, x) => (a << 8 | x), 0); return { k: 'num', v: BigInt(v), t: T.int, tok: t }; }
    if (t.k === 'str') { let bytes = CC.unescape(t.v, t); while (peek().k === 'str') bytes = bytes.concat(CC.unescape(next().v, t)); return { k: 'str', bytes, tok: t }; }
    if (t.k === 'id') {
      if (t.v === '__func__' || t.v === '__FUNCTION__' || t.v === '__PRETTY_FUNCTION__') return { k: 'func', tok: t };
      if (t.v === 'sizeof' || t.v === '_Alignof' || t.v === '__alignof__') return sizeofExpr(t);
      if (t.v === '__builtin_offsetof') { expect('('); const ty = typeName(); expect(','); const path = [next().v]; while (accept('.')) path.push(next().v); expect(')'); return offsetof(ty, path, t); }
      if (t.v === '_Generic') err('_Generic is not supported by the browser compiler', t);
      const s = look(t.v);
      if (s && s.kind === 'enumc') return { k: 'num', v: BigInt(s.value), t: T.int, tok: t };
      if (s && s.kind === 'typedef') err(`'${t.v}' is a type, not a value`, t);
      return { k: 'id', name: t.v, tok: t };
    }
    if (t.v === '(') {
      if (is('{')) err('statement expressions ({ ... }) are not supported', t);
      const e = expr(); expect(')'); return e;
    }
    err(`expected an expression but found '${t.v}'`, t);
  }
  function offsetof(ty, path, t) {
    let off = 0, cur = ty;
    for (const n of path) { if (!isAgg(cur)) err('offsetof needs a struct', t); const m = cur.flat.find(x => x.name === n); if (!m) err(`no field '${n}'`, t); off += m.off; cur = m.type; }
    return { k: 'num', v: BigInt(off), t: T.ulong, tok: t };
  }
  function sizeofExpr(t) {
    const al = t.v !== 'sizeof';
    if (is('(') && isTypeStart(peek(1))) {
      const save = p; next(); const ty = typeName(); expect(')');
      if (is('{')) { p = save; const e = unary(); return { k: al ? 'alignof_e' : 'sizeof_e', a: e, tok: t }; }
      if (al) return { k: 'num', v: BigInt(ty.al), t: T.ulong, tok: t };
      return { k: 'sizeof_t', t: ty, tok: t };
    }
    const e = unary(); return { k: al ? 'alignof_e' : 'sizeof_e', a: e, tok: t };
  }
  function postfix() {
    let e = primary();
    for (;;) {
      const t = peek();
      if (accept('[')) { const i = expr(); expect(']'); e = { k: 'idx', a: e, i, tok: t }; }
      else if (accept('(')) { const args = []; if (!accept(')')) { do args.push(assign()); while (accept(',')); expect(')', 'after the arguments'); } e = { k: 'call', f: e, args, tok: t }; }
      else if (accept('.') || accept('->')) { const n = next(); if (n.k !== 'id') err('expected a field name', n); e = { k: 'mem', a: e, name: n.v, arrow: t.v === '->', tok: n }; }
      else if (accept('++') || accept('--')) e = { k: 'post', op: t.v, a: e, tok: t };
      else return e;
    }
  }
  function unary() {
    const t = peek();
    if (accept('++') || accept('--')) return { k: 'pre', op: t.v, a: unary(), tok: t };
    if (t.k === 'p' && ['-', '+', '!', '~', '*', '&'].includes(t.v)) { next(); return { k: 'un', op: t.v, a: cast(), tok: t }; }
    if (t.k === 'p' && t.v === '&&') err('labels as values are not supported', t);
    if (t.v === 'sizeof' || t.v === '_Alignof' || t.v === '__alignof__') { next(); return sizeofExpr(t); }
    return postfix();
  }
  function cast() {
    if (is('(') && isTypeStart(peek(1))) {
      const t = next(); const ty = typeName(); expect(')');
      if (is('{')) { const init = initializer(); let e = { k: 'clit', t: ty, init, tok: t }; return postfixOn(e); }
      return { k: 'cast', t: ty, a: cast(), tok: t };
    }
    return unary();
  }
  function postfixOn(e) {
    for (;;) {
      const t = peek();
      if (accept('[')) { const i = expr(); expect(']'); e = { k: 'idx', a: e, i, tok: t }; }
      else if (accept('.') || accept('->')) { const n = next(); e = { k: 'mem', a: e, name: n.v, arrow: t.v === '->', tok: n }; }
      else if (accept('++') || accept('--')) e = { k: 'post', op: t.v, a: e, tok: t };
      else return e;
    }
  }
  const PREC = { '||': 1, '&&': 2, '|': 3, '^': 4, '&': 5, '==': 6, '!=': 6, '<': 7, '>': 7, '<=': 7, '>=': 7, '<<': 8, '>>': 8, '+': 9, '-': 9, '*': 10, '/': 10, '%': 10 };
  function binary(min) {
    let a = cast();
    for (;;) {
      const t = peek(); const pr = t.k === 'p' ? PREC[t.v] : 0;
      if (!pr || pr < min) return a;
      next(); const b = binary(pr + 1); a = { k: 'bin', op: t.v, a, b, tok: t };
    }
  }
  function conditional() {
    const c = binary(1);
    if (is('?')) { const t = next(); const a = is(':') ? c : expr(); expect(':'); const b = conditional(); return { k: 'cond', c, a, b, tok: t }; }
    return c;
  }
  const ASG = new Set(['=', '+=', '-=', '*=', '/=', '%=', '<<=', '>>=', '&=', '^=', '|=']);
  function assign() {
    const a = conditional(); const t = peek();
    if (t.k === 'p' && ASG.has(t.v)) { next(); return { k: 'asg', op: t.v, a, b: assign(), tok: t }; }
    return a;
  }
  function expr() { let e = assign(); while (is(',')) { const t = next(); e = { k: 'comma', a: e, b: assign(), tok: t }; } return e; }

  function initializer() {
    const t = peek();
    if (!accept('{')) return { k: 'single', e: assign(), tok: t };
    const items = [];
    while (!accept('}')) {
      const des = [];
      for (;;) {
        if (accept('.')) { const n = next(); des.push({ field: n.v, tok: n }); }
        else if (is('[')) { next(); const e = conditional(); let hi = null; if (accept('...')) hi = conditional(); expect(']'); des.push({ index: Number(constInt(e)), hi: hi ? Number(constInt(hi)) : null, tok: t }); }
        else break;
      }
      if (des.length) { if (!accept('=')) err("expected '=' after designator"); }
      items.push({ des, v: initializer() });
      if (!accept(',')) { expect('}', 'at the end of the initializer'); break; }
    }
    return { k: 'list', items, tok: t };
  }

  /* -------- statements -------- */
  function declaration(ds, local) {
    const items = [];
    if (accept(';')) { return { k: 'decl', items, tok: ds.tok }; }
    do {
      const d = declarator(false);
      const type = d.apply(ds.type);
      const it = { name: d.name, type, stor: ds.stor, tok: d.tok, params: d.params };
      skipAttr();
      if (ds.stor === 'typedef') {
        declare(d.name, { kind: 'typedef', type });
        items.push({ ...it, typedef: true });
        continue;
      }
      declare(d.name, { kind: 'var' });
      if (accept('=')) it.init = initializer();
      items.push(it);
    } while (accept(','));
    expect(';', 'at the end of the declaration');
    return { k: 'decl', items, tok: ds.tok, local };
  }
  function block() {
    const t = expect('{'); push(); const items = [];
    while (!accept('}')) { if (peek().k === 'eof') err("missing '}' at the end of the block", t); items.push(blockItem()); }
    pop(); return { k: 'block', items, tok: t };
  }
  function blockItem() {
    if (is('_Static_assert')) { staticAssert(); return { k: 'empty' }; }
    if (isTypeStart(peek()) && !(peek(1).v === ':' && peek(1).k === 'p')) { const ds = declSpec(); return declaration(ds, true); }
    return stmt();
  }
  function stmt() {
    const t = peek();
    if (t.k === 'id') {
      switch (t.v) {
        case 'if': { next(); expect('('); const c = expr(); expect(')'); const a = stmt(); let b = null; if (accept('else')) b = stmt(); return { k: 'if', c, a, b, tok: t }; }
        case 'while': { next(); expect('('); const c = expr(); expect(')'); return { k: 'while', c, body: stmt(), tok: t }; }
        case 'do': { next(); const body = stmt(); expect('while'); expect('('); const c = expr(); expect(')'); expect(';'); return { k: 'do', c, body, tok: t }; }
        case 'for': {
          next(); expect('('); push(); let init = null, c = null, inc = null;
          if (!accept(';')) { if (isTypeStart(peek())) init = declaration(declSpec(), true); else { init = { k: 'expr', e: expr(), tok: peek() }; expect(';'); } }
          if (!is(';')) c = expr(); expect(';');
          if (!is(')')) inc = expr(); expect(')');
          const body = stmt(); pop();
          return { k: 'for', init, c, inc, body, tok: t };
        }
        case 'return': { next(); const e = is(';') ? null : expr(); expect(';', 'after return'); return { k: 'ret', e, tok: t }; }
        case 'break': next(); expect(';'); return { k: 'break', tok: t };
        case 'continue': next(); expect(';'); return { k: 'cont', tok: t };
        case 'switch': { next(); expect('('); const e = expr(); expect(')'); return { k: 'switch', e, body: stmt(), tok: t }; }
        case 'case': { next(); const e = conditional(); let hi = null; if (accept('...')) hi = conditional(); expect(':'); const v = constInt(e); return { k: 'case', v, hi: hi ? constInt(hi) : null, s: is('}') ? { k: 'empty' } : stmt(), tok: t }; }
        case 'default': next(); expect(':'); return { k: 'default', s: is('}') ? { k: 'empty' } : stmt(), tok: t };
        case 'goto': err('goto is not supported by the browser compiler', t);
      }
      if (peek(1).v === ':' && peek(1).k === 'p' && !isTypedef(t)) { next(); next(); return { k: 'label', name: t.v, s: is('}') ? { k: 'empty' } : stmt(), tok: t }; }
    }
    if (is('{')) return block();
    if (accept(';')) return { k: 'empty', tok: t };
    const e = expr(); expect(';', 'at the end of the statement'); return { k: 'expr', e, tok: t };
  }

  /* -------- top level -------- */
  const top = [];
  while (peek().k !== 'eof') {
    if (accept(';')) continue;
    if (is('_Static_assert')) { staticAssert(); continue; }
    const ds = declSpec();
    if (!ds) err(`expected a declaration but found '${peek().v}'`);
    if (accept(';')) continue;
    const save = p;
    const d = declarator(false);
    const type = d.apply(ds.type);
    skipAttr();
    if (type.k === 'fn' && is('{') && ds.stor !== 'typedef') {
      declare(d.name, { kind: 'var' });
      push();
      const ps = d.params || { names: [] };
      ps.names.forEach((n, i) => { if (n) declare(n, { kind: 'var' }); });
      const body = block();
      pop();
      top.push({ k: 'fndef', name: d.name, type, pnames: ps.names, ptoks: ps.toks || [], stor: ds.stor, body, tok: d.tok });
      continue;
    }
    p = save;
    top.push(declaration(ds, false));
  }
  return top;
}
CC.parse = parse;
})(globalThis);
