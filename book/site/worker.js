/* DSA-in-C book: compiles and runs one C program away from the page, so a long loop never freezes the book. MIT License. */
'use strict';
const v = (self.location.search.match(/v=(\w+)/) || [, 'dev'])[1];
importScripts(...['pp', 'headers', 'parse', 'gen', 'rt'].map(f => `cc/${f}.js?v=${v}`));
self.onmessage = e => {
  const j = e.data;
  let prog;
  try { prog = CC.compile(j.src, { file: j.file, files: j.files || {}, extra: j.extra || [] }); }
  catch (err) { postMessage({ t: 'cerr', msg: err.message, file: err.file, line: err.line, col: err.col }); return; }
  const dec = [new TextDecoder(), new TextDecoder(), new TextDecoder()];
  let buf = '', fdNow = 1, last = Date.now();
  const flush = () => { if (buf) { postMessage({ t: 'out', fd: fdNow, s: buf }); buf = ''; } last = Date.now(); };
  const t0 = performance.now();
  const r = CC.run(prog, {
    stdin: j.stdin || '', env: j.env || {}, prog: './' + (j.file || 'a.c').split('/').pop().replace(/\.c$/, ''), maxOut: 4 << 20,
    onWrite: (fd, bytes) => {
      if (fd !== fdNow) { flush(); fdNow = fd; }
      buf += dec[fd].decode(bytes, { stream: true });
      if (buf.length > 8192 || Date.now() - last > 60) flush();
    },
  });
  flush();
  postMessage({ t: 'done', code: r.code, trap: r.trap, leaks: r.leaks, ms: Math.round(performance.now() - t0) });
};
