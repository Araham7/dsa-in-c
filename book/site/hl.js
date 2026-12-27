/* DSA-in-C book: colours C code (used by the build and by the editor). Plain JavaScript. MIT License. */
(function (G) {
'use strict';
const KW = new Set('auto break case const continue default do else enum extern for goto if inline register restrict return sizeof static struct switch typedef union volatile while _Alignas _Alignof _Atomic _Bool _Generic _Noreturn _Static_assert _Thread_local'.split(' '));
const TY = new Set('void char short int long float double signed unsigned bool size_t ptrdiff_t FILE int8_t int16_t int32_t int64_t uint8_t uint16_t uint32_t uint64_t uintptr_t intptr_t time_t clock_t __int128'.split(' '));
const CO = new Set('NULL true false EOF INT_MAX INT_MIN LLONG_MAX LLONG_MIN UINT_MAX SIZE_MAX RAND_MAX EXIT_SUCCESS EXIT_FAILURE stdin stdout stderr'.split(' '));
const esc = s => s.replace(/[&<>]/g, c => c === '&' ? '&amp;' : c === '<' ? '&lt;' : '&gt;');
const RE = /(\/\*[\s\S]*?(?:\*\/|$))|(\/\/[^\n]*)|("(?:[^"\\\n]|\\.)*"?)|('(?:[^'\\\n]|\\.)*'?)|(^[ \t]*#[ \t]*\w+)|(\b(?:0[xX][0-9a-fA-F]+|0[bB][01]+|\d+\.?\d*(?:[eE][+-]?\d+)?|\.\d+(?:[eE][+-]?\d+)?)[uUlLfF]*\b)|([A-Za-z_]\w*)(?=(\s*\()?)/gm;
function hlC(src) {
  let out = '', last = 0, m;
  RE.lastIndex = 0;
  while ((m = RE.exec(src))) {
    if (m.index > last) out += esc(src.slice(last, m.index));
    const t = m[0];
    let c = null;
    if (m[1] || m[2]) c = 'c'; else if (m[3]) c = 's'; else if (m[4]) c = 's'; else if (m[5]) c = 'p'; else if (m[6]) c = 'n';
    else if (m[7]) c = KW.has(t) ? 'k' : TY.has(t) ? 't' : CO.has(t) ? 'o' : m[8] ? 'f' : null;
    if (m[5]) {
      out += `<span class="p">${esc(t)}</span>`;
      const rest = src.slice(RE.lastIndex).match(/^[ \t]*(<[^>\n]*>|"[^"\n]*")?/);
      if (rest && rest[1]) { out += esc(rest[0].slice(0, rest[0].length - rest[1].length)) + `<span class="s">${esc(rest[1])}</span>`; RE.lastIndex += rest[0].length; }
    } else out += c ? `<span class="${c}">${esc(t)}</span>` : esc(t);
    last = RE.lastIndex;
    if (!t.length) RE.lastIndex++;
  }
  return out + esc(src.slice(last));
}
G.hlC = hlC;
if (typeof module !== 'undefined') module.exports = { hlC };
})(typeof globalThis !== 'undefined' ? globalThis : this);
