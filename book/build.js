/* Builds the DSA-in-C book website into _site/ from the course folders (en, hinglish, hi, bn).
   The notes, the problems and the C code are read straight from the repository, so a fix in a .md or .c file
   shows up in the book after the next build. Usage: node book/build.js     MIT License. */
'use strict';
const fs = require('fs'), path = require('path');
const ROOT = path.join(__dirname, '..'), OUT = path.join(ROOT, '_site');
const { marked } = require('./vendor/marked.js');
const { hlC } = require('./site/hl.js');
const LANGS = ['en', 'hinglish', 'hi', 'bn'];

const rm = d => fs.rmSync(d, { recursive: true, force: true });
const mk = d => fs.mkdirSync(d, { recursive: true });
const cp = (a, b) => { mk(path.dirname(b)); fs.copyFileSync(a, b); };
const esc = s => s.replace(/[&<>"]/g, c => ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;' }[c]));
const un = s => s.replace(/&lt;/g, '<').replace(/&gt;/g, '>').replace(/&quot;/g, '"').replace(/&#39;/g, "'").replace(/&amp;/g, '&');
const text = h => un(h.replace(/<[^>]+>/g, ' ')).replace(/\s+/g, ' ').trim();

/* Visualizers that belong to a chapter, by phase and the English chapter title. */
const VIZ = [
  ['phase-05', /^2\. Binary search/, 'search'], ['phase-05', /^9\. Bubble/, 'sort:bubble'], ['phase-05', /^10\. Selection/, 'sort:selection'],
  ['phase-05', /^11\. Insertion/, 'sort:insertion'], ['phase-05', /^12\. Shell/, 'sort:shell'], ['phase-05', /^13\. Merge/, 'sort:merge'],
  ['phase-05', /^14\. Quick sort/, 'sort:quick'], ['phase-05', /^16\. Heap sort/, 'sort:heap'],
  ['phase-06', /^4\. Insertion/, 'list:insert'], ['phase-06', /^5\. Deletion/, 'list:delete'], ['phase-06', /^11\. Reversal/, 'list:reverse'],
  ['phase-07', /^2\. Array-based stack/, 'stack'], ['phase-07', /^15\. Circular queue/, 'queue'],
  ['phase-09', /^4\. Traversals/, 'tree:inorder'], ['phase-09', /^9\. BST search/, 'tree:insert'],
  ['phase-10', /^3\. BFS/, 'graph:bfs'], ['phase-10', /^4\. DFS/, 'graph:dfs'], ['phase-10', /^11\. Dijkstra/, 'graph:dijkstra'],
];

function md(src) { return marked.parse(src, { gfm: true }); }

/* Turns rendered markdown into book HTML: coloured code, diagrams, file cards. */
function post(h, phase, lang) {
  h = h.replace(/<pre><code(?: class="language-(\w+)")?>([\s\S]*?)<\/code><\/pre>/g, (_, lg, c) => {
    c = un(c).replace(/\n$/, '');
    if (lg === 'mermaid') return `<pre class="mermaid">${esc(c)}</pre>`;
    if (lg === 'c' || (!lg && /;\s*$|#include|\bint\b/m.test(c) && !/^\s*[├└│]/m.test(c))) {
      const full = /\bmain\s*\(/.test(c);
      return `<div class="code" data-run="${full ? 1 : ''}"><pre><code>${hlC(c)}</code></pre></div>`;
    }
    return `<div class="code plain"><pre><code>${esc(c)}</code></pre></div>`;
  });
  /* 📄 Example: `examples/x.c` -> the paragraph stays, file cards follow */
  h = h.replace(/<p>📄([\s\S]*?)<\/p>/g, (all, inner) => {
    const files = [...inner.matchAll(/<code>((?:examples|solutions)\/[\w.\-/]+)<\/code>/g)].map(m => m[1]);
    const shown = files.filter(f => /\.c$|\/$/.test(f));
    const para = `<p class="ref">📄${inner.replace(/<code>((?:examples|solutions)\/[\w.\-/]+)<\/code>/g, (_, f) => `<a class="fref" data-f="${phase}/${f}">${f}</a>`)}</p>`;
    return para + shown.map(f => `<div class="file" data-f="${phase}/${f}"></div>`).join('');
  });
  h = h.replace(/<table>[\s\S]*?<\/table>/g, t => `<div class="tb">${t}</div>`);
  return h;
}

function slug(s) { return s.toLowerCase().replace(/<[^>]+>/g, '').replace(/[^\p{L}\p{N}]+/gu, '-').replace(/^-|-$/g, ''); }

/* README.md of a phase -> title, goal, groups ("# Part A") and chapters ("## ...") */
function readPhase(lang, dir) {
  const src = fs.readFileSync(path.join(ROOT, lang, dir, 'README.md'), 'utf8');
  const lines = src.split('\n');
  let title = '', intro = [], chapters = [], cur = null, group = null, inFence = false;
  for (const ln of lines) {
    if (/^```/.test(ln)) inFence = !inFence;
    if (!inFence && /^# /.test(ln)) {
      if (!title) { title = ln.slice(2).trim(); continue; }
      group = ln.slice(2).trim(); cur = null; continue;
    }
    if (!inFence && /^## /.test(ln)) { cur = { title: ln.slice(3).trim(), group, md: [] }; chapters.push(cur); continue; }
    (cur ? cur.md : intro).push(ln);
  }
  return { title, intro: intro.join('\n'), chapters };
}

function readProblems(lang, dir) {
  const f = path.join(ROOT, lang, dir, 'problems', 'PROBLEMS.md');
  if (!fs.existsSync(f)) return null;
  const lines = fs.readFileSync(f, 'utf8').split('\n');
  let title = '', intro = [], sections = [], sec = null, pr = null, inFence = false;
  for (const ln of lines) {
    if (/^```/.test(ln)) inFence = !inFence;
    if (!inFence && /^# /.test(ln) && !title) { title = ln.slice(2).trim(); continue; }
    if (!inFence && /^## /.test(ln)) { sec = { title: ln.slice(3).trim(), intro: [], problems: [] }; sections.push(sec); pr = null; continue; }
    const m = !inFence && ln.match(/^### (P\d+)\s*(🟢|🟡|🔴)?\s*(.*)$/);
    if (m) { if (!sec) { sec = { title: '', intro: [], problems: [] }; sections.push(sec); } pr = { id: m[1], diff: m[2] === '🟢' ? 1 : m[2] === '🟡' ? 2 : m[2] === '🔴' ? 3 : 0, title: m[3].trim(), md: [] }; sec.problems.push(pr); continue; }
    (pr ? pr.md : sec ? sec.intro : intro).push(ln);
  }
  return { title, intro: intro.join('\n'), sections };
}

/* the "### P02 — ..." section of solutions/SOLUTIONS.md, as HTML */
function answerOf(lang, dir, id) {
  const f = path.join(ROOT, lang, dir, 'solutions', 'SOLUTIONS.md');
  if (!fs.existsSync(f)) return '';
  const m = fs.readFileSync(f, 'utf8').match(new RegExp('^### ' + id + '\\b[^\\n]*\\n([\\s\\S]*?)(?=^#{2,3} |(?![\\s\\S]))', 'm'));
  return m ? post(md(m[1].replace(/\n---\s*$/, '')), dir, lang) : '';
}

function filesOf(lang, dir) {
  const out = [];
  const walk = (rel) => {
    const abs = path.join(ROOT, lang, dir, rel);
    for (const f of fs.readdirSync(abs).sort()) {
      const r = rel ? rel + '/' + f : f, a = path.join(abs, f);
      if (fs.statSync(a).isDirectory()) walk(r);
      else if (/\.(c|h)$|Makefile$/.test(f)) out.push(r);
    }
  };
  for (const sub of ['examples', 'solutions']) if (fs.existsSync(path.join(ROOT, lang, dir, sub))) walk(sub);
  return out;
}

function build() {
  rm(OUT); mk(OUT);
  const site = path.join(__dirname, 'site');
  for (const f of fs.readdirSync(site)) cp(path.join(site, f), path.join(OUT, f));
  for (const f of fs.readdirSync(path.join(__dirname, 'cc'))) cp(path.join(__dirname, 'cc', f), path.join(OUT, 'cc', f));
  fs.writeFileSync(path.join(OUT, '.nojekyll'), '');
  const phases = fs.readdirSync(path.join(ROOT, 'en')).filter(d => /^phase-\d\d/.test(d)).sort();
  const stats = {};
  for (const lang of LANGS) {
    const book = { lang, parts: [] }, search = [];
    const en = lang === 'en' ? null : phases.map(d => readPhase('en', d));
    phases.forEach((dir, pi) => {
      const id = dir.slice(0, 8), ph = readPhase(lang, dir), prob = readProblems(lang, dir), files = filesOf(lang, dir);
      const enPh = en ? en[pi] : ph;
      const goal = (ph.intro.match(/^>[\s\S]*?(?=\n[^>]|\n$|$)/m) || [''])[0];
      const chapters = [];
      let howto = '', toc = false;
      ph.chapters.forEach((c, ci) => {
        const enTitle = enPh.chapters[ci] ? enPh.chapters[ci].title : c.title;
        if (/^How to use/i.test(enTitle)) { howto = post(md(c.md.join('\n')), dir, lang); return; }
        if (/^Table of Contents/i.test(enTitle)) { toc = true; return; }
        let html = post(md(c.md.join('\n')), dir, lang);
        const v = VIZ.find(([p, re]) => p === id && re.test(enTitle));
        if (v) {
          const k = v[2];
          const p0 = html.indexOf('<p>'), at = p0 >= 0 ? html.indexOf('</p>', p0) : -1;
          const block = `<div class="viz" data-k="${k}"></div>`;
          html = at > 0 ? html.slice(0, at + 4) + block + html.slice(at + 4) : block + html;
        }
        chapters.push({ title: c.title, group: c.group, html });
        search.push({ u: `${id}/${chapters.length}`, t: c.title, p: ph.title, x: text(html).slice(0, 6000) });
      });
      const part = { id, dir, title: ph.title, goal: post(md(goal), dir, lang), howto, chapters: chapters.map(c => ({ t: c.title, g: c.group })), files, problems: 0 };
      let problems = null;
      if (prob) {
        problems = { title: prob.title, intro: post(md(prob.intro), dir, lang), sections: prob.sections.map(s => ({
          title: s.title, intro: post(md(s.intro.join('\n')), dir, lang),
          problems: s.problems.map(p => {
            const body = p.md.join('\n');
            const sols = [...body.matchAll(/`(solutions\/[\w.\-/]+\.c)`/g)].map(m => m[1]);
            const h = post(md(body.replace(/^📄.*$/gm, '')), dir, lang);
            search.push({ u: `${id}/problems/${p.id}`, t: `${p.id} ${p.title}`, p: ph.title, x: text(h).slice(0, 1500) });
            /* a problem with no program (a proof on paper) gets its worked answer from solutions/SOLUTIONS.md */
            const ans = sols.length ? '' : answerOf(lang, dir, p.id);
            return { id: p.id, diff: p.diff, title: p.title, html: h, sols, ...(ans ? { ans } : {}) };
          }) })) };
        part.problems = problems.sections.reduce((a, s) => a + s.problems.length, 0);
      }
      book.parts.push(part);
      mk(path.join(OUT, 'data', lang));
      fs.writeFileSync(path.join(OUT, 'data', lang, id + '.json'), JSON.stringify({ id, dir, title: ph.title, chapters, problems }));
      for (const f of files) cp(path.join(ROOT, lang, dir, f), path.join(OUT, 'src', lang, dir, f));
    });
    const readme = fs.readFileSync(path.join(ROOT, lang, 'README.md'), 'utf8');
    book.title = (readme.match(/^# (.*)$/m) || ['', 'DSA in C'])[1];
    book.intro = post(md(readme.replace(/^# .*$/m, '').split(/\n## /)[0]), '', lang);
    /* extra pages (book/pages/<name>.<lang>.md), such as "Run on your computer with gcc" */
    const pages = {};
    for (const f of fs.readdirSync(path.join(__dirname, 'pages')).filter(f => f.endsWith('.' + lang + '.md'))) {
      const name = f.split('.')[0], src = fs.readFileSync(path.join(__dirname, 'pages', f), 'utf8'), html = post(md(src), '', lang);
      pages[name] = html;
      search.push({ u: name, t: (src.match(/^# (.*)$/m) || ['', name])[1], p: '', x: text(html).slice(0, 4000) });
    }
    fs.writeFileSync(path.join(OUT, 'data', lang, 'pages.json'), JSON.stringify(pages));
    fs.writeFileSync(path.join(OUT, 'data', lang, 'book.json'), JSON.stringify(book));
    fs.writeFileSync(path.join(OUT, 'data', lang, 'search.json'), JSON.stringify(search));
    stats[lang] = { parts: book.parts.length, chapters: book.parts.reduce((a, p) => a + p.chapters.length, 0), problems: book.parts.reduce((a, p) => a + p.problems, 0) };
  }
  const rep = path.join(ROOT, 'book', 'test', 'cc-report.json');
  if (fs.existsSync(rep)) cp(rep, path.join(OUT, 'data', 'cc-report.json'));
  /* gcc's output of every solution, for Submit (book/test/expected.js) */
  const exp = path.join(ROOT, 'book', 'test', 'expected.json');
  if (fs.existsSync(exp)) cp(exp, path.join(OUT, 'data', 'expected.json'));
  else fs.writeFileSync(path.join(OUT, 'data', 'expected.json'), '{}');
  /* cache-busting: the page asks for files with ?v=<hash of all assets> */
  const h = require('crypto').createHash('sha1');
  for (const f of fs.readdirSync(site)) h.update(fs.readFileSync(path.join(site, f)));
  for (const f of fs.readdirSync(path.join(__dirname, 'cc'))) h.update(fs.readFileSync(path.join(__dirname, 'cc', f)));
  /* the book's text and programs too, so a reader never keeps an old copy of a changed chapter */
  const walk = d => { for (const f of fs.readdirSync(d).sort()) { const q = path.join(d, f); if (fs.statSync(q).isDirectory()) walk(q); else { h.update(q.slice(OUT.length)); h.update(fs.readFileSync(q)); } } };
  walk(path.join(OUT, 'data')); walk(path.join(OUT, 'src'));
  const v = h.digest('hex').slice(0, 8);
  const idx = path.join(OUT, 'index.html');
  const html = fs.readFileSync(idx, 'utf8').replace(/\?v=dev/g, '?v=' + v);
  fs.writeFileSync(idx, html);
  /* the service worker keeps these files for offline use */
  const shell = new Set([...html.matchAll(/(?:src|href)="([^"#]+\?v=\w+)"/g)].map(m => m[1]));
  shell.add('worker.js?v=' + v); for (const f of ['pp', 'headers', 'parse', 'gen', 'rt']) shell.add(`cc/${f}.js?v=${v}`);
  for (const f of ['manifest.webmanifest', 'icon-192.png', 'icon-512.png', 'icon-maskable.png', 'apple-touch-icon.png']) shell.add(f);
  const sw = path.join(OUT, 'sw.js');
  fs.writeFileSync(sw, fs.readFileSync(sw, 'utf8').replace("const V = 'dev', SHELL = [];", `const V = '${v}', SHELL = ${JSON.stringify([...shell])};`));
  fs.writeFileSync(path.join(OUT, 'data', 'version.json'), JSON.stringify({ v, built: new Date().toISOString() }));
  console.log('built _site', JSON.stringify(stats));
}
build();
