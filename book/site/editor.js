/* DSA-in-C book: the code editor page. Own small editor (no library): colours, line numbers, auto-indent,
   brackets, live error check with the book's C compiler, Run in a Web Worker, files of the part. MIT License. */
'use strict';
const HELLO = '#include <stdio.h>\n\nint main(void)\n{\n    printf("Hello, DSA in C!\\n");\n    return 0;\n}\n';

/* a code editing box: a transparent textarea over a coloured <pre> */
function CodeBox(host, opts) {
  host.innerHTML = '<div class="ce"><div class="gut"></div><div class="area"><pre aria-hidden="true"></pre><textarea spellcheck="false" autocapitalize="off" autocomplete="off" autocorrect="off" wrap="off"></textarea></div></div>';
  const gut = $('.gut', host), area = $('.area', host), pre = $('pre', host), ta = $('textarea', host);
  let err = null;
  const lines = () => ta.value.split('\n').length;
  function paint() {
    const v = ta.value;
    let h = hlC(v);
    if (err && err.line) {
      const parts = h.split('\n'), i = err.line - 1;
      if (parts[i] != null) parts[i] = `<span class="eline">${parts[i] || ' '}</span>`;
      h = parts.join('\n');
    }
    pre.innerHTML = h + '\n ';
    const n = lines();
    let g = ''; for (let i = 1; i <= n; i++) g += (err && err.line === i ? `<span class="er">${i}</span>` : i) + '\n';
    gut.innerHTML = g;
    ta.style.height = pre.offsetHeight + 'px';
    ta.style.width = Math.max(area.clientWidth, pre.scrollWidth) + 'px';
    const old = $('.emsg', area); if (old) old.remove();
    if (err && err.line) {
      const lh = parseFloat(getComputedStyle(pre).lineHeight) || 21;
      const m = document.createElement('div'); m.className = 'emsg'; m.textContent = err.msg;
      m.style.top = (10 + err.line * lh) + 'px'; area.appendChild(m);
    }
  }
  area.addEventListener('scroll', () => { gut.scrollTop = area.scrollTop; });
  const api = {
    get value() { return ta.value; }, set value(v) { ta.value = v; paint(); },
    setError(e) { err = e; paint(); }, focus() { ta.focus(); }, paint,
    gotoLine(n) { const pos = ta.value.split('\n').slice(0, n - 1).join('\n').length + (n > 1 ? 1 : 0); ta.focus(); ta.setSelectionRange(pos, pos); const lh = parseFloat(getComputedStyle(pre).lineHeight) || 21; area.scrollTop = Math.max(0, (n - 5) * lh); },
  };
  function edit(text, s, e, caretFrom, caretTo) {
    ta.setRangeText(text, s, e, 'end');
    if (caretFrom != null) ta.setSelectionRange(caretFrom, caretTo != null ? caretTo : caretFrom);
    changed();
  }
  const PAIR = { '(': ')', '[': ']', '{': '}', '"': '"', "'": "'" };
  ta.addEventListener('keydown', e => {
    const v = ta.value, s = ta.selectionStart, en = ta.selectionEnd;
    if (e.key === 'Enter' && (e.ctrlKey || e.metaKey)) { e.preventDefault(); opts.onRun && opts.onRun(); return; }
    if (e.key === 'Tab') {
      e.preventDefault();
      const ls = v.lastIndexOf('\n', s - 1) + 1;
      if (s === en && !e.shiftKey) { edit('    ', s, en); return; }
      const le = v.indexOf('\n', en - 1 < s ? s : en - 1); const end = le < 0 ? v.length : le;
      const blk = v.slice(ls, end).split('\n').map(l => e.shiftKey ? l.replace(/^ {1,4}|^\t/, '') : '    ' + l).join('\n');
      edit(blk, ls, end, ls, ls + blk.length); return;
    }
    if (e.key === 'Enter') {
      e.preventDefault();
      const ls = v.lastIndexOf('\n', s - 1) + 1, ind = v.slice(ls, s).match(/^[ \t]*/)[0];
      const before = v[s - 1], after = v[s];
      if (before === '{' && after === '}') { edit('\n' + ind + '    \n' + ind, s, en, s + ind.length + 5); return; }
      edit('\n' + ind + (before === '{' ? '    ' : ''), s, en); return;
    }
    if (e.key === '}' && s === en) {
      const ls = v.lastIndexOf('\n', s - 1) + 1;
      if (/^\s+$/.test(v.slice(ls, s)) && v.slice(ls, s).length >= 4) { e.preventDefault(); edit('}', s - 4, s); return; }
    }
    if (PAIR[e.key] && !e.ctrlKey && !e.metaKey) {
      if ((e.key === '"' || e.key === "'") && v[s] === e.key && s === en) { e.preventDefault(); ta.setSelectionRange(s + 1, s + 1); return; }
      if (s !== en) { e.preventDefault(); edit(e.key + v.slice(s, en) + PAIR[e.key], s, en, s + 1, en + 1); return; }
      if (/[\s)\]};,]|^$/.test(v[s] || '') && !((e.key === "'" || e.key === '"') && /\w/.test(v[s - 1] || ''))) { e.preventDefault(); edit(e.key + PAIR[e.key], s, en, s + 1); return; }
    }
    if ((e.key === ')' || e.key === ']') && v[s] === e.key && s === en) { e.preventDefault(); ta.setSelectionRange(s + 1, s + 1); return; }
    if (e.key === 'Backspace' && s === en && PAIR[v[s - 1]] && v[s] === PAIR[v[s - 1]]) { e.preventDefault(); edit('', s - 1, s + 1); return; }
    if (e.key === '/' && (e.ctrlKey || e.metaKey)) {
      e.preventDefault();
      const ls = v.lastIndexOf('\n', s - 1) + 1, le0 = v.indexOf('\n', Math.max(s, en - 1)), le = le0 < 0 ? v.length : le0;
      const L = v.slice(ls, le).split('\n'), all = L.every(l => /^\s*\/\//.test(l) || !l.trim());
      const blk = L.map(l => all ? l.replace(/^(\s*)\/\/ ?/, '$1') : (l.trim() ? l.replace(/^(\s*)/, '$1// ') : l)).join('\n');
      edit(blk, ls, le, ls, ls + blk.length); return;
    }
  });
  let tmr = null;
  function changed() { paint(); if (opts.onChange) { clearTimeout(tmr); tmr = setTimeout(() => opts.onChange(ta.value), 450); } }
  ta.addEventListener('input', changed);
  new ResizeObserver(() => paint()).observe(area);
  return api;
}

const Editor = (() => {
  let st = null;   /* page state */
  const key = p => `src:${LANG}:${p}`;
  function compileCheck() {
    if (!st) return;
    const tab = st.tabs[st.cur];
    const files = {}; st.tabs.forEach(t => { if (t.path.endsWith('.h')) files[t.rel] = t.val; });
    const mainT = st.tabs[0], extra = st.tabs.filter((t, i) => i > 0 && t.path.endsWith('.c')).map(t => ({ file: t.rel, src: t.val }));
    let e = null;
    try { CC.compile(mainT.val, { file: mainT.rel, files: { ...st.headers, ...files }, extra }); } catch (x) { e = x; }
    st.err = e;
    const box = $('.errs', st.root);
    if (!e) { box.className = 'errs ok'; box.textContent = '✓ ' + T('ok'); }
    else { box.className = 'errs'; box.innerHTML = `✗ ${T('cerr')}: <a href="javascript:void 0">${esc((e.file || '') + ':' + (e.line || '?'))}</a> ${esc(e.message)}`; $('a', box).onclick = () => { const i = st.tabs.findIndex(t => t.rel === e.file || t.rel.endsWith('/' + e.file) || e.file === t.name); if (i >= 0) { showTab(i); st.box.gotoLine(e.line); } }; }
    const inThis = e && (e.file === tab.rel || e.file === tab.name || (tab.rel && tab.rel.endsWith('/' + e.file)));
    st.box.setError(inThis ? { line: e.line, msg: e.message } : null);
  }
  function showTab(i) {
    st.cur = i; const t = st.tabs[i];
    st.box.value = t.val;
    $$('.tabs button', st.root).forEach((b, k) => b.classList.toggle('on', k === i));
    compileCheck();
  }
  function saveTab() {
    const t = st.tabs[st.cur]; t.val = st.box.value;
    if (t.val !== t.orig) store.set(key(t.path), t.val); else { try { localStorage.removeItem('dsa-' + key(t.path)); } catch (e) { } }
    $$('.tree a', st.root).forEach(a => a.classList.toggle('mod', !!store.get(key(a.dataset.p), null)));
  }
  async function open(main, q) {
    const root = main;
    let tabs = [], title = '', dir = null, headers = {}, all = [], practice = null;
    if (q.f && q.practice) {   /* practice: your own version of a solution, checked by Submit */
      const j = await loadJob(q.f);
      dir = j.dir; all = j.all; headers = j.files;
      const orig = Practice.starter(j.src, { todo: T('todoStub'), mine: T('mineMain') }), path = 'practice/' + dir + '/' + j.file;
      tabs.push({ rel: j.file, name: j.file.split('/').pop(), path, orig, val: store.get(key(path), orig) });
      practice = { sol: j.src, pid: q.p || '', part: dir.slice(0, 8), key: dir + '/' + j.file, kind: Practice.kind(j.src) };
      title = `✍ ${q.p ? q.p + ' · ' : ''}${j.file.split('/').pop()}`;
    } else if (q.f) {
      const j = await loadJob(q.f);
      dir = j.dir; all = j.all; headers = j.files;
      const mk = (rel, src) => ({ rel, name: rel.split('/').pop(), path: dir + '/' + rel, orig: src, val: store.get(key(dir + '/' + rel), src) });
      tabs.push(mk(j.file, j.src)); j.extra.forEach(x => tabs.push(mk(x.file, x.src)));
      const inc = [...j.src.matchAll(/#include\s+"([^"]+)"/g)].map(m => m[1]);
      for (const h of inc) {
        const base = j.file.includes('/') ? j.file.slice(0, j.file.lastIndexOf('/') + 1) : '';
        const rel = normPath(base + h);
        if (headers[rel] != null && !tabs.some(t => t.rel === rel)) tabs.push(mk(rel, headers[rel]));
      }
      title = q.f.endsWith('/') ? q.f : q.f.split('/').slice(1).join('/');
    } else {
      const snip = q.snip && sessionStorage.getItem('dsa-snip');
      const src = snip || store.get(key('scratch'), HELLO);
      tabs.push({ rel: 'main.c', name: 'main.c', path: 'scratch', orig: HELLO, val: src });
      if (snip) store.set(key('scratch'), snip);
      title = T('newFile');
    }
    const b = await book();
    const partSel = `<select class="psel">${b.parts.map(p => `<option value="${p.dir}"${p.dir === dir ? ' selected' : ''}>${T('part')} ${+p.id.slice(6)}: ${esc(p.title.replace(/^(Phase|फ़ेज़)\s*\d+\s*[—-]\s*/, ''))}</option>`).join('')}</select>`;
    root.innerHTML = `<div class="ed">
      <div class="etop"><span class="fname">${esc(title)}</span>
        ${practice ? `<a class="btn" href="#/${LANG}/${practice.part}/problems/${practice.pid}">← ${esc(practice.pid || T('problems'))}</a><button class="btn pri bsub">✔ ${T('submit')}</button>` : ''}
        <button class="btn ${practice ? '' : 'pri '}brun">${ICON.run}${T('run')}</button><button class="btn bres">${T('reset')}</button><button class="btn bcopy">${ICON.copy}${T('copy')}</button><button class="btn bdl">${T('download')}</button><a class="btn" href="#/${LANG}/editor">${T('newFile')}</a>
        <label class="tip"><input type="checkbox" class="quick" ${store.get('quick', '1') === '1' ? 'checked' : ''}> ${T('quick')}</label></div>
      <div class="tree">${partSel}<div class="tl"></div></div>
      <div class="work"><div style="display:flex;flex-direction:column;min-height:0"><div class="tabs">${tabs.map((t, i) => `<button>${esc(t.name)}</button>`).join('')}</div><div class="cbox" style="flex:1;min-height:0"></div><p class="errs"></p></div>
        <div class="bot"><pre class="out"></pre><div class="inbox"><label>${T('stdin')}</label><textarea class="stdin" spellcheck="false">${esc(store.get('stdin', ''))}</textarea></div></div></div></div>
      <p class="tip">${T('tip')}</p>`;
    st = { root, tabs, cur: 0, headers, dir, run: null, practice };
    st.box = CodeBox($('.cbox', root), { onChange: () => { saveTab(); compileCheck(); }, onRun: runIt });
    $$('.tabs button', root).forEach((bt, i) => bt.onclick = () => { saveTab(); showTab(i); });
    const psel = $('.psel', root);
    const fillTree = async d => {
      const p = b.parts.find(x => x.dir === d) || b.parts[0];
      const groups = {}; p.files.filter(f => /\.(c|h)$/.test(f)).forEach(f => { const g = f.split('/')[0]; (groups[g] = groups[g] || []).push(f); });
      $('.tl', root).innerHTML = Object.entries(groups).map(([g, fs]) => `<div class="td">${g === 'examples' ? T('examples') : g === 'solutions' ? T('showSol').replace(/ .*/, '') + 's' : g}</div>` +
        fs.map(f => { const path = p.dir + '/' + f; const multi = /\/[^/]+\//.test(f.slice(g.length)); const tgt = multi ? p.dir + '/' + f.slice(0, f.lastIndexOf('/') + 1) : path;
          return `<a data-p="${path}" data-t="${esc(tgt)}" class="${tabs.some(t => t.path === path) ? 'on' : ''}${store.get(key(path), null) ? ' mod' : ''}" title="${esc(f)}">${esc(f.slice(g.length + 1))}</a>`; }).join('')).join('');
      $$('.tl a', root).forEach(a => a.onclick = () => { location.hash = `#/${LANG}/editor?f=${encodeURIComponent(a.dataset.t)}`; });
    };
    psel.onchange = () => fillTree(psel.value);
    fillTree(dir || b.parts[0].dir);
    $('.brun', root).onclick = runIt;
    if (practice) $('.bsub', root).onclick = submitIt;
    $('.bres', root).onclick = () => { const t = st.tabs[st.cur]; if (t.val === t.orig || confirm(T('resetQ'))) { st.box.value = t.orig; saveTab(); compileCheck(); } };
    $('.bcopy', root).onclick = e => copyText(st.box.value, e.currentTarget);
    $('.bdl', root).onclick = () => { const t = st.tabs[st.cur]; const a = document.createElement('a'); a.href = URL.createObjectURL(new Blob([st.box.value], { type: 'text/x-c' })); a.download = t.name; a.click(); setTimeout(() => URL.revokeObjectURL(a.href), 1000); };
    $('.quick', root).onchange = e => store.set('quick', e.target.checked ? '1' : '0');
    $('.stdin', root).oninput = e => store.set('stdin', e.target.value);
    where(T('editor') + ' · ' + title);
    showTab(0);
    st.box.focus();
  }
  /* Submit: your functions with the solution's own tests, then the output compared with gcc's */
  const LIMIT = 20;
  async function submitIt() {
    if (!st || !st.practice) return;
    if (st.run) { st.run.stop(); return; }
    saveTab(); compileCheck();
    const P = st.practice, me = st.tabs[0], ob = outBox($('.out', st.root)), btn = $('.bsub', st.root);
    if (st.err) { ob.info(`${T('cerr')}: ${st.err.file || ''}:${st.err.line || '?'}: ${st.err.message}`, 'e'); return; }
    ob.info(T('checking'));
    const exp = await getJSON('data/expected.json').catch(() => ({}));
    const E = exp[P.key], todo = Practice.todo(me.val);
    const files = { ...st.headers }; st.tabs.forEach(t => { if (t.path.endsWith('.h')) files[t.rel] = t.val; });
    let o = '', e = '', late = false;
    $('.out', st.root).textContent = '';
    btn.innerHTML = ICON.stop + T('stop');
    const run = st.run = Runner.run({ file: me.rel, src: Practice.check(me.val, P.sol), files, extra: [], stdin: '', env: { QUICK: '1' } },
      (fd, s) => { if (fd === 1) { o += s; ob.out(1, s); } else e += s; },
      m => {
        clearTimeout(timer); if (!st) return; st.run = null; btn.innerHTML = '✔ ' + T('submit');
        if (m.t === 'stopped') { ob.info(late ? T('tle', { s: LIMIT }) : T('stopped'), late ? 'e' : 'i'); return; }
        if (m.t === 'cerr') { ob.done(m); return; }
        const r = Practice.result(e); let pass = true;
        if (r.err) ob.out(2, r.err + '\n');
        if (m.trap) { ob.info(T('crashed', { t: m.trap }), 'e'); if (gccHint(m.trap)) ob.info(gccHint(m.trap)); pass = false; }
        else if (m.code) { ob.info(T('exitNz', { c: m.code }), 'e'); pass = false; }
        if (P.kind === 'fn') {
          const bad = r.bad || !r.end; if (bad) pass = false;
          ob.info((bad ? '✗ ' : '✓ ') + T('chkPass', { ok: r.ok, all: r.ok + r.bad }), bad ? 'e' : 'g');
          if (r.first) ob.info(T('chkFirst', { e: r.first }), 'e');
        }
        if (E) {
          if (o === E.out) ob.info('✓ ' + T('outSame'), 'g');
          else { pass = false; const a = E.out.split('\n'), b = o.split('\n'), i = Math.max(0, a.findIndex((x, k) => x !== b[k])); ob.info('✗ ' + T('outDiff', { n: i + 1, a: JSON.stringify(a[i] || ''), b: JSON.stringify(b[i] == null ? '' : b[i]) }), 'e'); }
        } else ob.info(T('outVar'));
        if (todo.length) { pass = false; ob.info(T('stillTodo', { f: todo.join(', ') }), 'e'); }
        if (pass) { Solved.add(P.part + '/' + P.pid); ob.info('🎉 ' + T('solvedMsg'), 'g'); }
      });
    const timer = setTimeout(() => { late = true; run.stop(); }, LIMIT * 1000);
  }
  function runIt() {
    if (!st) return;
    const btn = $('.brun', st.root);
    if (st.run) { st.run.stop(); return; }
    saveTab();
    const files = { ...st.headers }; st.tabs.forEach(t => { if (t.path.endsWith('.h')) files[t.rel] = t.val; });
    const m = st.tabs[0], extra = st.tabs.filter((t, i) => i > 0 && t.path.endsWith('.c')).map(t => ({ file: t.rel, src: t.val }));
    const ob = outBox($('.out', st.root));
    btn.innerHTML = ICON.stop + T('stop');
    st.run = Runner.run({ file: m.rel, src: m.val, files, extra, stdin: $('.stdin', st.root).value, env: $('.quick', st.root).checked ? { QUICK: '1' } : {} }, ob.out,
      r => { if (!st) return; st.run = null; btn.innerHTML = ICON.run + T('run'); ob.done(r); if (r.t === 'cerr') compileCheck(); });
  }
  return {
    page: (main, q) => open(main, q),
    leave() { if (st && st.run) st.run.stop(); st = null; },
    refresh() { if (st) st.box.paint(); },
  };
})();
function normPath(p) { const o = []; for (const x of p.split('/')) { if (x === '..') o.pop(); else if (x && x !== '.') o.push(x); } return o.join('/'); }
