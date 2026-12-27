/* DSA-in-C book: the website (pages, sidebar, language, search, Run buttons). Plain JavaScript, no framework. MIT License. */
'use strict';
const REPO = 'https://github.com/Araham7/dsa-in-c';
const $ = (s, r = document) => r.querySelector(s), $$ = (s, r = document) => [...r.querySelectorAll(s)];
const esc = s => String(s).replace(/[&<>"]/g, c => ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;' }[c]));
const VER = (document.querySelector('script[src^="app.js"]').src.match(/v=(\w+)/) || [, 'dev'])[1];
const store = { get(k, d) { try { const v = localStorage.getItem('dsa-' + k); return v == null ? d : v; } catch (e) { return d; } }, set(k, v) { try { localStorage.setItem('dsa-' + k, v); } catch (e) { } } };

/* ---------------- data ---------------- */
const cache = new Map();
function getJSON(u) {
  if (!cache.has(u)) cache.set(u, fetch(u + '?v=' + VER).then(r => { if (!r.ok) throw new Error(r.status); return r.json(); }).catch(e => { cache.delete(u); throw e; }));
  return cache.get(u);
}
function getText(u) {
  if (!cache.has(u)) cache.set(u, fetch(u + '?v=' + VER).then(r => { if (!r.ok) throw new Error(u + ': ' + r.status); return r.text(); }).catch(e => { cache.delete(u); throw e; }));
  return cache.get(u);
}
const book = () => getJSON(`data/${LANG}/book.json`);
const phase = id => getJSON(`data/${LANG}/${id}.json`);
const srcUrl = (f, lang = LANG) => `src/${lang}/${f}`;

/* ---------------- running C programs (in a Web Worker) ---------------- */
const Runner = {
  spare: null,
  make() { return new Worker('worker.js?v=' + VER); },
  /* job: { file, src, files, extra, stdin, env } */
  run(job, onOut, onDone) {
    const w = this.spare || this.make(); this.spare = null;
    let done = false;
    const t0 = performance.now();
    w.onmessage = e => {
      const m = e.data;
      if (m.t === 'out') onOut(m.fd, m.s);
      else if (m.t === 'done' || m.t === 'cerr') { done = true; w.terminate(); m.ms = m.ms != null ? m.ms : Math.round(performance.now() - t0); onDone(m); }
    };
    w.onerror = e => { if (!done) { done = true; w.terminate(); onDone({ t: 'done', code: 1, trap: 'internal error: ' + e.message, ms: 0 }); } };
    w.postMessage(job);
    setTimeout(() => { if (!this.spare) this.spare = this.make(); }, 50);
    return { stop() { if (!done) { done = true; w.terminate(); onDone({ t: 'stopped' }); } } };
  },
};
/* loads a course file with the headers of its part; f = 'phase-06-linked-lists/examples/08_reverse.c' or a folder ending in / */
async function loadJob(f, lang = LANG) {
  const dir = f.split('/')[0], rel = f.slice(dir.length + 1);
  const b = await book(); const part = b.parts.find(p => p.dir === dir);
  const all = part ? part.files : [];
  const files = {};
  await Promise.all(all.filter(x => x.endsWith('.h')).map(async x => { files[x] = await getText(srcUrl(dir + '/' + x, lang)); }));
  if (rel.endsWith('/')) {
    const cs = all.filter(x => x.startsWith(rel) && x.endsWith('.c')).sort((a, b) => (b.endsWith('main.c') ? 1 : 0) - (a.endsWith('main.c') ? 1 : 0));
    const srcs = await Promise.all(cs.map(x => getText(srcUrl(dir + '/' + x, lang))));
    return { file: cs[0], src: srcs[0], files, extra: cs.slice(1).map((x, i) => ({ file: x, src: srcs[i + 1] })), dir, all };
  }
  return { file: rel, src: await getText(srcUrl(f, lang)), files, extra: [], dir, all };
}
/* output box helper */
function outBox(pre) {
  pre.textContent = '';
  const add = (s, cls) => { const sp = document.createElement('span'); if (cls) sp.className = cls; sp.textContent = s; pre.appendChild(sp); if (pre.scrollHeight - pre.scrollTop - pre.clientHeight < 80) pre.scrollTop = pre.scrollHeight; };
  return {
    out: (fd, s) => add(s, fd === 2 ? 'e' : null),
    info: (s, cls) => add((pre.textContent && !pre.textContent.endsWith('\n') ? '\n' : '') + s + '\n', cls || 'i'),
    done(m) {
      if (m.t === 'stopped') { this.info(T('stopped')); return; }
      if (m.t === 'cerr') { this.info(`${T('cerr')}: ${m.file || ''}${m.line ? ':' + m.line + (m.col ? ':' + m.col : '') : ''}: ${m.msg}`, 'e'); if (gccHint(m.msg)) this.info(gccHint(m.msg)); return; }
      if (m.trap) { this.info(m.trap, 'e'); if (gccHint(m.trap)) this.info(gccHint(m.trap)); }
      this.info(T(m.code ? 'exitBad' : 'exitOk', { c: m.code, ms: m.ms }), m.code ? 'e' : 'g');
      if (m.leaks) this.info(m.leaks.blocks ? T('leak', { n: m.leaks.blocks, b: m.leaks.bytes }) : T('leakNone'), m.leaks.blocks ? 'e' : 'i');
    },
  };
}
const ICON = {
  run: '<svg viewBox="0 0 24 24"><path d="M7 5v14l11-7z"/></svg>', code: '<svg viewBox="0 0 24 24"><path d="M8 7l-5 5 5 5M16 7l5 5-5 5"/></svg>',
  edit: '<svg viewBox="0 0 24 24"><path d="M4 20h4L19 9l-4-4L4 16z"/></svg>', copy: '<svg viewBox="0 0 24 24"><rect x="8" y="8" width="12" height="12" rx="2"/><path d="M16 8V5a1 1 0 0 0-1-1H5a1 1 0 0 0-1 1v10a1 1 0 0 0 1 1h3"/></svg>',
  stop: '<svg viewBox="0 0 24 24"><rect x="6" y="6" width="12" height="12" rx="1"/></svg>', chev: '<svg class="chev" viewBox="0 0 24 24"><path d="M9 6l6 6-6 6"/></svg>',
};
/* problems you solved with Submit, kept in this browser: 'phase-06/P03' */
const Solved = {
  all() { try { return new Set(JSON.parse(store.get('solved', '[]'))); } catch (e) { return new Set(); } },
  has(k) { return this.all().has(k); },
  add(k) { const s = this.all(); s.add(k); store.set('solved', JSON.stringify([...s])); },
  remove(k) { const s = this.all(); s.delete(k); store.set('solved', JSON.stringify([...s])); },
  count(id) { let n = 0; for (const k of this.all()) if (k.startsWith(id + '/')) n++; return n; },
};
/* a link that opens a new GitHub issue with the page and the language filled in */
function reportLink(title) {
  const L = { en: 'English', hinglish: 'Hinglish', hi: 'Hindi', bn: 'Bangla' }[LANG] || LANG;
  const t = `[Mistake] ${title} (${L})`, page = location.href;
  const body = `Page: ${page}\nLanguage: ${L}\n\nWhat is wrong:\n\n\nWhat it should be:\n`;
  return `<p class="report"><a href="${REPO}/issues/new?title=${encodeURIComponent(t)}&body=${encodeURIComponent(body)}" target="_blank" rel="noopener">⚑ ${T('reportMistake')}</a></p>`;
}
function download(name, text) {
  const a = document.createElement('a'); a.href = URL.createObjectURL(new Blob([text], { type: 'text/x-c' })); a.download = name; a.click();
  setTimeout(() => URL.revokeObjectURL(a.href), 2000);
}
/* when the browser compiler meets something it does not have, point to gcc */
const gccHint = msg => /not supported/i.test(msg || '') ? `${T('gccHint')} ${location.origin + location.pathname}#/${LANG}/gcc` : '';
async function copyText(s, btn) {
  try { await navigator.clipboard.writeText(s); } catch (e) { const t = document.createElement('textarea'); t.value = s; document.body.appendChild(t); t.select(); document.execCommand('copy'); t.remove(); }
  if (btn) { const o = btn.innerHTML; btn.textContent = T('copied'); setTimeout(() => { btn.innerHTML = o; }, 1200); }
}

/* a card for one course file: Code / Run / Edit */
function fileCard(el) {
  const f = el.dataset.f, name = f.split('/').slice(1).join('/');
  el.innerHTML = `<div class="fh"><span class="fn">${esc(name)}</span>
    <button class="btn bc">${ICON.code}${T('code')}</button><button class="btn pri br">${ICON.run}${T('run')}</button><a class="btn be" href="#/${LANG}/editor?f=${encodeURIComponent(f)}">${ICON.edit}${T('edit')}</a><button class="btn bd" title="${T('downloadC')}">⬇</button></div><div class="fb" hidden></div>`;
  const body = $('.fb', el); let shown = null, job = null;
  const ensure = async () => { if (!job) job = await loadJob(f); return job; };
  $('.bc', el).onclick = async e => {
    if (shown === 'code') { body.hidden = true; shown = null; e.currentTarget.innerHTML = ICON.code + T('code'); return; }
    const btn = e.currentTarget;
    body.hidden = false; body.innerHTML = `<pre class="src"><code>${T('loading')}</code></pre>`;
    try {
      const j = await ensure();
      const parts = [[j.file, j.src], ...j.extra.map(x => [x.file, x.src])];
      body.innerHTML = parts.map(([n, s]) => (parts.length > 1 ? `<div class="fn" style="padding:6px 12px">${esc(n)}</div>` : '') + `<pre class="src"><code>${hlC(s)}</code></pre>`).join('');
      shown = 'code'; btn.innerHTML = ICON.code + T('hideCode');
    } catch (err) { body.innerHTML = `<p class="errs">${T('failed')}</p>`; }
  };
  $('.bd', el).onclick = async () => { try { const j = await ensure(); download(j.file.split('/').pop(), j.src); j.extra.forEach(x => download(x.file.split('/').pop(), x.src)); } catch (e) { } };
  let running = null;
  $('.br', el).onclick = async e => {
    const btn = e.currentTarget;
    if (running) { running.stop(); return; }
    body.hidden = false; shown = 'out';
    body.innerHTML = '<pre class="out"></pre>';
    const ob = outBox($('.out', body)); ob.info(T('compiling'));
    let j; try { j = await ensure(); } catch (err) { ob.info(T('failed'), 'e'); return; }
    $('.out', body).textContent = '';
    btn.innerHTML = ICON.stop + T('stop');
    running = Runner.run({ file: j.file, src: j.src, files: j.files, extra: j.extra, stdin: '', env: { QUICK: '1' } }, ob.out, m => { running = null; btn.innerHTML = ICON.run + T('run'); ob.done(m); });
  };
}

/* ---------------- page decoration after render ---------------- */
function hydrate(root) {
  $$('.code', root).forEach(div => {
    const src = $('code', div).textContent;
    const a = document.createElement('div'); a.className = 'acts';
    a.innerHTML = `<button class="btn">${ICON.copy}${T('copy')}</button>` + (div.dataset.run ? `<button class="btn pri">${ICON.edit}${T('run')}</button><button class="btn" title="${T('downloadC')}">⬇ .c</button>` : '');
    a.children[0].onclick = e => copyText(src, e.currentTarget);
    if (a.children[1]) a.children[1].onclick = () => { sessionStorage.setItem('dsa-snip', src); location.hash = `#/${LANG}/editor?snip=1`; };
    if (a.children[2]) a.children[2].onclick = () => download('program.c', src + '\n');
    div.appendChild(a);
  });
  $$('.file[data-f]', root).forEach(fileCard);
  $$('a.fref', root).forEach(a => {
    a.onclick = () => { const c = $(`.file[data-f="${a.dataset.f}"]`, root); if (c) c.scrollIntoView({ behavior: 'smooth', block: 'center' }); else location.hash = `#/${LANG}/editor?f=${encodeURIComponent(a.dataset.f)}`; };
  });
  $$('.viz[data-k]', root).forEach(el => VIZ.mount(el, el.dataset.k));
  mermaidRender(root);
}
let mermaidP = null;
async function mermaidRender(root) {
  const nodes = $$('pre.mermaid', root || document);
  if (!nodes.length) return;
  nodes.forEach(n => { if (!n.dataset.src) n.dataset.src = n.textContent; else { n.textContent = n.dataset.src; n.removeAttribute('data-processed'); } });
  try {
    if (!mermaidP) mermaidP = import('https://cdn.jsdelivr.net/npm/mermaid@11.4.1/dist/mermaid.esm.min.mjs').then(m => m.default);
    const mm = await mermaidP;
    mm.initialize({ startOnLoad: false, theme: document.documentElement.dataset.theme === 'dark' ? 'dark' : 'default', securityLevel: 'strict', fontFamily: 'system-ui, sans-serif' });
    await mm.run({ nodes });
    nodes.forEach(n => { if (n.querySelector('svg') && !n.querySelector('.mmz')) { n.insertAdjacentHTML('beforeend', '<span class="mmz">⤢</span>'); n.title = T('mmOpen'); n.onclick = () => mmView(n); } });
  } catch (e) { nodes.forEach(n => n.classList.add('mmtext')); /* without internet the diagram stays as text */ }
}
/* a diagram on the whole screen: pinch or wheel to zoom, drag to move, double-tap to fit */
function mmView(n) {
  let v = $('#mmv');
  if (!v) {
    document.body.insertAdjacentHTML('beforeend', `<div id="mmv" role="dialog" hidden><div class="mmh"><span></span><button class="btn" data-z="-">−</button><button class="btn" data-z="+">+</button><button class="btn" data-z="0">⟲</button><button class="btn pri" data-z="x">✕</button></div><div class="mmc"></div></div>`);
    v = $('#mmv');
  }
  const c = $('.mmc', v), svg = n.querySelector('svg').cloneNode(true);
  $('.mmh span', v).textContent = T('mmHint');
  c.innerHTML = ''; c.append(svg); svg.removeAttribute('style');
  const vb = (svg.getAttribute('viewBox') || '0 0 800 600').split(/[\s,]+/).map(Number), W0 = vb[2], H0 = vb[3];
  svg.setAttribute('width', W0); svg.setAttribute('height', H0); svg.style.width = W0 + 'px'; svg.style.height = H0 + 'px';
  let k = 1, x = 0, y = 0;
  const set = () => { svg.style.transform = `translate(${x}px,${y}px) scale(${k})`; };
  const fit = () => { const r = c.getBoundingClientRect(); k = Math.min(r.width / W0, r.height / H0) * .94; x = (r.width - W0 * k) / 2; y = (r.height - H0 * k) / 2; set(); };
  const zoomAt = (f, px, py) => { const nk = Math.max(.1, Math.min(12, k * f)); x = px - (px - x) * nk / k; y = py - (py - y) * nk / k; k = nk; set(); };
  const ptr = new Map(); let last = null, tap = 0;
  c.onpointerdown = e => { c.setPointerCapture(e.pointerId); ptr.set(e.pointerId, [e.clientX, e.clientY]); last = null; };
  c.onpointermove = e => {
    if (!ptr.has(e.pointerId)) return; ptr.set(e.pointerId, [e.clientX, e.clientY]);
    const ps = [...ptr.values()], r = c.getBoundingClientRect(), m = [ps.reduce((s, p) => s + p[0], 0) / ps.length - r.left, ps.reduce((s, p) => s + p[1], 0) / ps.length - r.top];
    const d = ps.length > 1 ? Math.hypot(ps[0][0] - ps[1][0], ps[0][1] - ps[1][1]) : 0;
    if (last) { x += m[0] - last.m[0]; y += m[1] - last.m[1]; if (d && last.d) zoomAt(d / last.d, m[0], m[1]); else set(); }
    last = { m, d };
  };
  c.onpointerup = c.onpointercancel = e => { ptr.delete(e.pointerId); last = null; const t = Date.now(); if (e.type === 'pointerup' && !ptr.size) { if (t - tap < 320) fit(); tap = t; } };
  c.onwheel = e => { e.preventDefault(); const r = c.getBoundingClientRect(); zoomAt(e.deltaY > 0 ? .88 : 1.14, e.clientX - r.left, e.clientY - r.top); };
  const close = () => { v.hidden = true; document.removeEventListener('keydown', key); };
  const key = e => { if (e.key === 'Escape') close(); };
  v.querySelectorAll('[data-z]').forEach(b => b.onclick = () => { const z = b.dataset.z, r = c.getBoundingClientRect(); if (z === 'x') close(); else if (z === '0') fit(); else zoomAt(z === '+' ? 1.3 : 1 / 1.3, r.width / 2, r.height / 2); });
  document.addEventListener('keydown', key);
  v.hidden = false; requestAnimationFrame(fit);
}

/* ---------------- shell: bar, sidebar, language ---------------- */
let route = { lang: 'en', parts: [], q: {} };
function parseHash() {
  const h = decodeURIComponent(location.hash.replace(/^#\/?/, ''));
  const [p, qs] = h.split('?');
  const parts = p.split('/').filter(Boolean), q = {};
  if (qs) for (const kv of qs.split('&')) { const [k, v] = kv.split('='); q[k] = v == null ? '' : decodeURIComponent(v); }
  let lang = parts[0];
  if (!I18N[lang]) { lang = store.get('lang', (navigator.language || '').startsWith('hi') ? 'hi' : (navigator.language || '').startsWith('bn') ? 'bn' : 'en'); if (!I18N[lang]) lang = 'en'; }
  else parts.shift();
  return { lang, parts, q };
}
function href(...p) { return '#/' + [LANG, ...p].join('/'); }
/* Bangla text uses the Noto Bengali fonts (only their Bengali letters are downloaded) */
function bnFont() {
  if (document.getElementById('bnf')) return;
  for (const [f, w] of [['noto-serif-bengali', 400], ['noto-serif-bengali', 700], ['noto-sans-bengali', 400], ['noto-sans-bengali', 700]]) {
    const l = document.createElement('link'); l.rel = 'stylesheet'; if (!document.getElementById('bnf')) l.id = 'bnf';
    l.href = `https://cdn.jsdelivr.net/npm/@fontsource/${f}@6.0.0/bengali-${w}.css`; document.head.append(l);
  }
}
function setLang(l) {
  LANG = l; store.set('lang', l);
  document.documentElement.lang = l === 'hinglish' ? 'hi-Latn' : l;
  if (l === 'bn') bnFont();
  $$('.lang button').forEach(b => b.classList.toggle('on', b.dataset.lang === l));
  $('#langSel').value = l;
  $('#bMenu').title = T('menu'); $('#bFind').title = T('search'); $('#bEdit').title = T('editor'); $('#bTheme').title = T('theme');
  $('#bEdit').href = href('editor'); $('#brand').href = href();
  $('#q').placeholder = T('search');
}
async function sidebar() {
  const b = await book(), side = $('#side');
  const open = new Set(JSON.parse(store.get('open', '[]')));
  const cur = route.parts[0];
  side.innerHTML = `<a href="${href()}" data-r="">${esc(T('home'))}</a>` + b.parts.map((p, i) => {
    const isOpen = open.has(p.id) || cur === p.id;
    let g = null, ch = '';
    p.chapters.forEach((c, k) => { if (c.g && c.g !== g) { g = c.g; ch += `<div class="grp">${esc(g.replace(/^Part [A-Z] — /, ''))}</div>`; } ch += `<a href="${href(p.id, k + 1)}" data-r="${p.id}/${k + 1}">${esc(c.t)}</a>`; });
    if (p.problems) ch += `<a href="${href(p.id, 'problems')}" data-r="${p.id}/problems">✍ ${esc(T('problems'))} (${p.problems})</a>`;
    return `<button class="pt" data-p="${p.id}" aria-expanded="${isOpen}"><span class="num">${i}</span><span>${esc(p.title.replace(/^(Phase|फ़ेज़|Phase)\s*\d+\s*[—-]\s*/, ''))}</span>${ICON.chev}</button><div class="sub${isOpen ? ' open' : ''}"><a href="${href(p.id)}" data-r="${p.id}">${esc(T('part'))} ${i}: ${esc(T('home'))}</a>${ch}</div>`;
  }).join('') + `<div class="tools"><a href="${href('editor')}" data-r="editor">⌨ ${esc(T('editor'))}</a><a href="${href('viz')}" data-r="viz">▶ ${esc(T('vizAll'))}</a><a href="${href('gcc')}" data-r="gcc">🖥 ${esc(T('gccPage'))}</a><a href="${href('about')}" data-r="about">⚙ ${esc(T('about'))}</a><a href="${REPO}" target="_blank" rel="noopener">⎇ ${esc(T('srcLink'))}</a></div>`;
  $$('.pt', side).forEach(btn => btn.onclick = () => {
    const sub = btn.nextElementSibling, o = !sub.classList.contains('open');
    sub.classList.toggle('open', o); btn.setAttribute('aria-expanded', o);
    o ? open.add(btn.dataset.p) : open.delete(btn.dataset.p); store.set('open', JSON.stringify([...open]));
  });
  markSide();
}
function markSide() {
  const r = route.parts.join('/');
  $$('#side a[data-r]').forEach(a => a.classList.toggle('on', a.dataset.r === r || (r.startsWith('editor') && a.dataset.r === 'editor')));
  const on = $('#side a.on'); if (on) { const sub = on.closest('.sub'); if (sub && !sub.classList.contains('open')) { sub.classList.add('open'); sub.previousElementSibling.setAttribute('aria-expanded', true); } }
}

/* ---------------- pages ---------------- */
const main = $('#main');
function where(s) { $('#where').textContent = s || ''; document.title = (s ? s + ' · ' : '') + 'DSA in C'; }
const partNo = id => +id.slice(6);
const short = t => t.replace(/^(Phase|फ़ेज़)\s*\d+\s*[—-]\s*/, '');

async function pgHome() {
  const b = await book();
  where('');
  main.innerHTML = `<div class="hero"><p class="kicker" style="color:#f4c95d">DSA in C</p><h1>${esc(b.title)}</h1>${b.intro}
    <a class="btn" href="${href('phase-00', 1)}">${T('start')} →</a><a class="btn" href="${href('editor')}">${ICON.code}${T('editor')}</a><a class="btn" href="${href('viz')}">${ICON.run}${T('vizAll')}</a></div>
    <div class="grid">${b.parts.map((p, i) => `<a class="cardp" href="${href(p.id)}"><span class="num">${T('part')} ${i}</span><h3>${esc(short(p.title))}</h3><small>${p.chapters.length} ${T('chapters')} · ${p.problems} ${T('problems')} · ${p.files.filter(f => f.endsWith('.c')).length} ${T('examples').toLowerCase()}</small></a>`).join('')}</div>
    <p class="foot">${T('lic')} · <a href="${REPO}" target="_blank" rel="noopener">${T('srcLink')}</a></p>`;
  hydrate(main);
}
function progress(n, t) { return `<span class="prog" title="${T('solvedN', { n, t })}"><span class="bar"><i style="width:${t ? Math.round(100 * n / t) : 0}%"></i></span>${T('solvedN', { n, t })}</span>`; }
async function pgPart(id) {
  const b = await book(), p = b.parts.find(x => x.id === id);
  if (!p) return notFound();
  where(`${T('part')} ${partNo(id)} · ${short(p.title)}`);
  let g = null, toc = '';
  p.chapters.forEach((c, k) => { if (c.g && c.g !== g) { g = c.g; toc += `<li class="g">${esc(g)}</li>`; } toc += `<li><a href="${href(id, k + 1)}">${esc(c.t)}</a></li>`; });
  const ex = p.files.filter(f => f.endsWith('.c') && f.startsWith('examples/'));
  main.innerHTML = `<p class="kicker">${T('part')} ${partNo(id)}</p><h1>${esc(p.title)}</h1>${p.goal}
    <p><a class="btn pri" href="${href(id, 1)}">${T('start')} →</a> ${p.problems ? `<a class="btn" href="${href(id, 'problems')}">✍ ${T('problems')} (${p.problems})</a> ${progress(Solved.count(id), p.problems)}` : ''}</p>
    <h2>${T('chapters')}</h2><ul class="toc">${toc}</ul>
    ${p.howto ? `<details><summary>${T('howto')}</summary>${p.howto}</details>` : ''}
    <h2>${T('examples')}</h2><ul class="flist">${ex.map(f => `<li><a href="${href('editor')}?f=${encodeURIComponent(p.dir + '/' + f)}">${esc(f.slice(9))}</a></li>`).join('')}</ul>
    ${navLinks(b, id, 0)}`;
  hydrate(main);
}
function navLinks(b, id, k, prob) {
  const pi = b.parts.findIndex(x => x.id === id), p = b.parts[pi];
  const seq = [];
  b.parts.forEach(x => { seq.push([x.id, 0, x.title]); x.chapters.forEach((c, i) => seq.push([x.id, i + 1, c.t])); if (x.problems) seq.push([x.id, 'problems', T('problems') + ' · ' + short(x.title)]); });
  const i = seq.findIndex(s => s[0] === id && String(s[1]) === String(prob ? 'problems' : k));
  const a = seq[i - 1], z = seq[i + 1];
  const lk = (s, cls, lab) => s ? `<a class="${cls}" href="${s[1] ? href(s[0], s[1]) : href(s[0])}"><small>${lab}</small>${esc(s[1] === 0 ? short(s[2]) : s[2])}</a>` : '';
  return `<div class="pnav">${lk(a, 'pv', '← ' + T('prev'))}${lk(z, 'nx', T('next') + ' →')}</div>`;
}
async function pgChapter(id, k) {
  const [b, ph] = await Promise.all([book(), phase(id)]);
  const c = ph.chapters[k - 1];
  if (!c) return notFound();
  where(`${T('part')} ${partNo(id)} · ${c.title}`);
  main.innerHTML = `<p class="kicker"><a href="${href(id)}">${T('part')} ${partNo(id)}: ${esc(short(ph.title))}</a>${c.group ? ' · ' + esc(c.group) : ''}</p><h1>${esc(c.title)}</h1>${c.html}${reportLink(`${T('part')} ${partNo(id)} · ${c.title}`)}${navLinks(b, id, k)}`;
  hydrate(main);
}
async function pgProblems(id, pid) {
  const [b, ph] = await Promise.all([book(), phase(id)]);
  const pr = ph.problems; if (!pr) return notFound();
  where(`${T('part')} ${partNo(id)} · ${T('problems')}`);
  const D = ['', 'easy', 'medium', 'hard'];
  const all = pr.sections.reduce((a, s) => a + s.problems.length, 0), done = Solved.all();
  const pract = p => p.sols.map(f => `<a class="btn pri bp" href="${href('editor')}?f=${encodeURIComponent(ph.dir + '/' + f)}&p=${p.id}&practice=1">✍ ${T('practice')}${p.sols.length > 1 ? ': ' + esc(f.slice(10)) : ''}</a>`).join(' ');
  main.innerHTML = `<p class="kicker"><a href="${href(id)}">${T('part')} ${partNo(id)}: ${esc(short(ph.title))}</a></p><h1>${esc(pr.title)}</h1><p>${progress(Solved.count(id), all)}</p>${pr.intro}` +
    pr.sections.map(s => `${s.title ? `<h2>${esc(s.title)}</h2>` : ''}${s.intro}` + s.problems.map(p => `<div class="prob${done.has(id + '/' + p.id) ? ' done' : ''}" id="${p.id}"><h3><span class="pid">${p.id}</span>${esc(p.title)}${p.diff ? `<span class="diff d${p.diff}">${T(D[p.diff])}</span>` : ''}${done.has(id + '/' + p.id) ? `<span class="solved">✓ ${T('solvedTag')}</span>` : ''}</h3>${p.html}
      ${p.sols.length ? `<p class="pacts">${pract(p)}</p>` : `<p class="pacts self"><small>${T('selfT')}</small><br><button class="btn ${done.has(id + '/' + p.id) ? '' : 'pri '}bself" data-k="${id}/${p.id}">${done.has(id + '/' + p.id) ? T('unmark') : '✓ ' + T('markDone')}</button></p>`}
      ${p.ans ? `<details class="sol"><summary>${T('showAns')}</summary><div class="ans">${p.ans}</div></details>` : ''}
      ${p.sols.map(f => `<details class="sol"><summary>${T('showSol')}: ${esc(f.slice(10))}</summary><div class="file" data-lf="${ph.dir}/${f}"></div></details>`).join('')}</div>`).join('')).join('') + reportLink(`${T('part')} ${partNo(id)} · ${T('problems')}`) + navLinks(b, id, 0, true);
  /* a proof on paper: the reader marks it solved, or not, by hand */
  $$('.bself', main).forEach(bt => bt.onclick = () => { const k = bt.dataset.k; if (Solved.has(k)) Solved.remove(k); else Solved.add(k); pgProblems(id, k.split('/')[1]); });
  $$('details.sol', main).forEach(d => d.addEventListener('toggle', () => { const c = $('.file', d); if (!c) return; if (d.open && !c.dataset.f) { c.dataset.f = c.dataset.lf; fileCard(c); $('.bc', c).click(); } }));
  hydrate(main);
  if (pid) { const el = document.getElementById(pid); if (el) el.scrollIntoView(); }
}
async function pgViz() {
  where(T('vizAll'));
  const K = [['sort:bubble', 'Sorting'], ['search', 'Binary search'], ['list:insert', 'Linked list'], ['stack', 'Stack'], ['queue', 'Queue'], ['tree:insert', 'Binary search tree'], ['graph:bfs', 'Graph']];
  main.innerHTML = `<h1>${T('vizAll')}</h1>` + K.map(([k, t]) => `<h2>${t}</h2><div class="viz" data-k="${k}"></div>`).join('');
  hydrate(main);
}
async function pgAbout() {
  where(T('about'));
  main.innerHTML = `<h1>${T('about')}</h1><p>${T('aboutT')}</p><p><a href="${href('gcc')}">🖥 ${T('gccPage')}</a></p><p>${T('report')}</p><div id="rep">${T('loading')}</div>`;
  try {
    const r = await getJSON('data/cc-report.json');
    const n = r.results.length, same = r.results.filter(x => x.status.startsWith('PASS')).length;
    const slow = r.results.filter(x => x.ms > 5000);
    const bad = r.results.filter(x => !x.status.startsWith('PASS'));
    $('#rep').innerHTML = `<div class="tb rep"><table><tr><th>gcc</th><td>${esc(r.gcc || '')}</td></tr><tr><th>${T('same')}</th><td class="okc">${same} / ${n}</td></tr>
      <tr><th>${T('slow')}</th><td>${slow.length}</td></tr><tr><th>${T('lastBuilt')}</th><td>${esc(r.date || '')}</td></tr></table></div>
      ${bad.length ? `<h2>≠ gcc</h2><ul>${bad.map(x => `<li><code>${esc(x.file)}</code>: ${esc(x.status)} ${esc(x.error || '')}</li>`).join('')}</ul>` : ''}
      ${slow.length ? `<h2>${T('slow')}</h2><ul>${slow.map(x => `<li><code>${esc(x.file)}</code>: ${(x.ms / 1000).toFixed(1)} s</li>`).join('')}</ul>` : ''}`;
  } catch (e) { $('#rep').textContent = ''; }
}
async function pgGcc() {
  where(T('gccPage'));
  const pg = await getJSON(`data/${LANG}/pages.json`);
  main.innerHTML = pg.gcc + reportLink(T('gccPage'));
  hydrate(main);
}
function notFound() { where(''); main.innerHTML = `<h1>${T('notFound')}</h1><p><a href="${href()}">${T('home')}</a></p>`; }

let renderId = 0;
async function render() {
  route = parseHash();
  if (route.lang !== LANG || !$('#side').children.length) { setLang(route.lang); await sidebar().catch(() => { }); }
  const my = ++renderId;
  document.body.classList.remove('nav'); $('#shade').hidden = true; $('#bMenu').setAttribute('aria-expanded', false);
  const [a, b2, c] = route.parts;
  main.classList.toggle('wide', a === 'editor');
  window.scrollTo(0, 0);
  if (window.Editor && Editor.leave) Editor.leave();
  try {
    if (!a) await pgHome();
    else if (a === 'editor') await Editor.page(main, route.q);
    else if (a === 'viz') await pgViz();
    else if (a === 'about') await pgAbout();
    else if (a === 'gcc') await pgGcc();
    else if (/^phase-\d\d$/.test(a) && !b2) await pgPart(a);
    else if (/^phase-\d\d$/.test(a) && b2 === 'problems') await pgProblems(a, c);
    else if (/^phase-\d\d$/.test(a) && /^\d+$/.test(b2)) await pgChapter(a, +b2);
    else notFound();
  } catch (e) { if (my === renderId) { main.innerHTML = `<h1>${T('failed')}</h1><p class="errs">${esc(e.message)}</p>`; } console.error(e); }
  if (my !== renderId) return;
  markSide();
  if (route.q.find) highlight(route.q.find);
}

/* ---------------- search ---------------- */
let sIndex = null, sSel = 0;
async function openFind() {
  $('#find').hidden = false; const q = $('#q'); q.focus(); q.select();
  if (!sIndex || sIndex.lang !== LANG) { sIndex = { lang: LANG, items: await getJSON(`data/${LANG}/search.json`) }; sIndex.items.forEach(x => { x.lt = x.t.toLowerCase(); x.lx = x.x.toLowerCase(); }); doFind(); }
}
function doFind() {
  const box = $('#qRes'), raw = $('#q').value.trim().toLowerCase();
  if (!raw || !sIndex) { box.innerHTML = ''; return; }
  const terms = raw.split(/\s+/).filter(Boolean);
  const res = [];
  for (const it of sIndex.items) {
    let score = 0, ok = true;
    for (const t of terms) { const inT = it.lt.includes(t), inX = it.lx.indexOf(t); if (!inT && inX < 0) { ok = false; break; } score += (inT ? 20 : 0) + (inX >= 0 ? 3 : 0); }
    if (ok) res.push([score, it]);
  }
  res.sort((a, b) => b[0] - a[0]);
  const hi = s => { let h = esc(s); for (const t of terms) h = h.replace(new RegExp(t.replace(/[.*+?^${}()|[\]\\]/g, '\\$&'), 'gi'), m => `<mark>${m}</mark>`); return h; };
  box.innerHTML = res.length ? res.slice(0, 40).map(([, it], i) => {
    const p = it.lx.indexOf(terms[0]); const sn = p >= 0 ? (p > 40 ? '…' : '') + it.x.slice(Math.max(0, p - 40), p + 110) + '…' : '';
    const [id, k, pid] = it.u.split('/');
    const u = k == null ? href(id) : k === 'problems' ? href(id, 'problems', pid) : href(id, k);
    return `<a href="${u}?find=${encodeURIComponent(terms[0])}" class="${i === sSel ? 'sel' : ''}">${hi(it.t)}<small>${esc(short(it.p))}</small><small>${hi(sn)}</small></a>`;
  }).join('') : `<p>${T('noRes')}</p>`;
}
function highlight(term) {
  const w = document.createTreeWalker(main, NodeFilter.SHOW_TEXT); let n;
  const t = term.toLowerCase();
  while ((n = w.nextNode())) {
    const i = n.data.toLowerCase().indexOf(t);
    if (i >= 0 && !n.parentElement.closest('.acts,.fh')) {
      const r = document.createRange(); r.setStart(n, i); r.setEnd(n, i + t.length);
      const m = document.createElement('mark'); r.surroundContents(m); m.scrollIntoView({ block: 'center' }); return;
    }
  }
}

/* ---------------- events ---------------- */
window.addEventListener('hashchange', render);
$$('.lang button').forEach(b => b.onclick = () => go(b.dataset.lang));
$('#langSel').onchange = e => go(e.target.value);
function go(l) { const r = parseHash(); location.hash = '#/' + [l, ...r.parts].join('/') + (Object.keys(r.q).length ? '?' + Object.entries(r.q).map(([k, v]) => k + '=' + encodeURIComponent(v)).join('&') : ''); }
$('#bMenu').onclick = () => { const o = !document.body.classList.contains('nav'); document.body.classList.toggle('nav', o); $('#shade').hidden = !o; $('#bMenu').setAttribute('aria-expanded', o); };
$('#shade').onclick = () => $('#bMenu').click();
$('#bTheme').onclick = () => { const d = document.documentElement, t = d.dataset.theme === 'dark' ? 'light' : 'dark'; d.dataset.theme = t; store.set('theme', t); mermaidRender(main); if (window.Editor && Editor.refresh) Editor.refresh(); };
$('#bFind').onclick = openFind;
$('#qClose').onclick = () => { $('#find').hidden = true; };
$('#find').onclick = e => { if (e.target.id === 'find') $('#find').hidden = true; };
$('#q').oninput = () => { sSel = 0; doFind(); };
$('#q').onkeydown = e => {
  const as = $$('#qRes a');
  if (e.key === 'ArrowDown' || e.key === 'ArrowUp') { e.preventDefault(); sSel = Math.max(0, Math.min(as.length - 1, sSel + (e.key === 'ArrowDown' ? 1 : -1))); as.forEach((a, i) => a.classList.toggle('sel', i === sSel)); if (as[sSel]) as[sSel].scrollIntoView({ block: 'nearest' }); }
  else if (e.key === 'Enter' && as[sSel]) { location.hash = as[sSel].getAttribute('href'); $('#find').hidden = true; }
  else if (e.key === 'Escape') $('#find').hidden = true;
};
$('#qRes').onclick = e => { if (e.target.closest('a')) $('#find').hidden = true; };
document.addEventListener('keydown', e => {
  if ((e.key === '/' || (e.key === 'k' && (e.ctrlKey || e.metaKey))) && !/INPUT|TEXTAREA|SELECT/.test(document.activeElement.tagName)) { e.preventDefault(); openFind(); }
});
if (!location.hash) location.replace('#/' + parseHash().lang + '/');
render();

/* ---------------- install as an app, and offline ---------------- */
function toast(t, ms = 6000) { const el = $('#toast'); el.textContent = t; el.hidden = false; clearTimeout(toast.t); toast.t = setTimeout(() => { el.hidden = true; }, ms); }
(function install() {
  const b = $('#bInst'), standalone = (window.matchMedia && matchMedia('(display-mode: standalone)').matches) || navigator.standalone;
  const ios = /iphone|ipad|ipod/i.test(navigator.userAgent) || (navigator.platform === 'MacIntel' && navigator.maxTouchPoints > 1);
  let ask = null;
  const label = () => { b.title = T('install'); b.setAttribute('aria-label', T('install')); };
  label(); window.addEventListener('hashchange', label);
  if (standalone) return;
  window.addEventListener('beforeinstallprompt', e => { e.preventDefault(); ask = e; b.hidden = false; });
  window.addEventListener('appinstalled', () => { ask = null; b.hidden = true; });
  if (ios) b.hidden = false;   /* Safari has no install prompt: the button shows how */
  b.onclick = async () => {
    if (ask) { ask.prompt(); const r = await ask.userChoice; if (r.outcome === 'accepted') b.hidden = true; ask = null; }
    else toast(ios ? T('iosT') : T('installT'));
  };
})();
if ('serviceWorker' in navigator && (location.protocol === 'https:' || location.hostname === 'localhost')) {
  navigator.serviceWorker.register('sw.js').then(() => navigator.serviceWorker.ready).then(() => {
    /* keep the whole text of the book in the reader's language, once per version */
    const k = 'offline-' + LANG + '-' + VER;
    if (store.get(k)) return;
    const idle = window.requestIdleCallback || (f => setTimeout(f, 3000));
    idle(async () => {
      try {
        const bk = await getJSON('data/' + LANG + '/book.json');
        for (const p of bk.parts) await getJSON('data/' + LANG + '/' + p.id + '.json');
        await getJSON('data/' + LANG + '/search.json');
        store.set(k, 1);
      } catch (e) { }
    });
  }).catch(() => { });
}
