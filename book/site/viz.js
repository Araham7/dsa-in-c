/* DSA-in-C book: step-by-step algorithm visualizers (sorting, binary search, linked list, stack, queue, BST, graphs).
   Plain JavaScript and SVG. MIT License. */
'use strict';
const VIZ = (() => {
  const rnd = (a, b) => a + Math.floor(Math.random() * (b - a + 1));
  const E = s => String(s).replace(/[&<>]/g, c => ({ '&': '&amp;', '<': '&lt;', '>': '&gt;' }[c]));
  const svg = (w, h, body) => `<svg class="vs" viewBox="0 0 ${w} ${h}" preserveAspectRatio="xMidYMid meet" style="max-height:${h}px">${body}</svg>`;
  const ARROW = '<defs><marker id="ah" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto-start-reverse"><path class="arh" d="M0 0L10 5L0 10z"/></marker></defs>';

  /* ---------------- sorting ---------------- */
  function* bubble(a, c) { const n = a.length; for (let i = 0; i < n - 1; i++) { let sw = false; for (let j = 0; j < n - 1 - i; j++) { c.cmp++; yield f(a, { [j]: 'cmp', [j + 1]: 'cmp' }, T('s_cmp', { i: j, j: j + 1 }), n - i); if (a[j] > a[j + 1]) { [a[j], a[j + 1]] = [a[j + 1], a[j]]; c.sw++; sw = true; yield f(a, { [j]: 'sw', [j + 1]: 'sw' }, T('s_swap', { i: j, j: j + 1 }), n - i); } } if (!sw) break; } }
  function* selection(a, c) { const n = a.length; for (let i = 0; i < n - 1; i++) { let m = i; for (let j = i + 1; j < n; j++) { c.cmp++; yield f(a, { [m]: 'pv', [j]: 'cmp' }, T('s_cmp', { i: m, j }), null, i); if (a[j] < a[m]) m = j; } if (m !== i) { [a[i], a[m]] = [a[m], a[i]]; c.sw++; yield f(a, { [i]: 'sw', [m]: 'sw' }, T('s_swap', { i, j: m }), null, i); } } }
  function* insertion(a, c) { for (let i = 1; i < a.length; i++) { const k = a[i]; let j = i - 1; yield f(a, { [i]: 'pv' }, 'key = ' + k); while (j >= 0) { c.cmp++; yield f(a, { [j]: 'cmp', [j + 1]: 'pv' }, T('s_cmp', { i: j, j: j + 1 })); if (a[j] <= k) break; a[j + 1] = a[j]; c.sw++; yield f(a, { [j + 1]: 'sw' }, T('s_set', { v: a[j], i: j + 1 })); j--; } a[j + 1] = k; yield f(a, { [j + 1]: 'sw' }, T('s_set', { v: k, i: j + 1 })); } }
  function* shell(a, c) { for (let g = a.length >> 1; g > 0; g >>= 1) { yield f(a, {}, T('s_gap', { g })); for (let i = g; i < a.length; i++) { const k = a[i]; let j = i; while (j >= g) { c.cmp++; yield f(a, { [j - g]: 'cmp', [j]: 'pv' }, T('s_cmp', { i: j - g, j })); if (a[j - g] <= k) break; a[j] = a[j - g]; c.sw++; j -= g; yield f(a, { [j + g]: 'sw' }, T('s_set', { v: a[j + g], i: j + g })); } a[j] = k; } } }
  function* merge(a, c) {
    function* ms(lo, hi) {
      if (hi - lo < 1) return; const mid = (lo + hi) >> 1; yield* ms(lo, mid); yield* ms(mid + 1, hi);
      const t = []; let i = lo, j = mid + 1;
      while (i <= mid && j <= hi) { c.cmp++; yield f(a, { [i]: 'cmp', [j]: 'cmp' }, T('s_cmp', { i, j }), null, null, [lo, hi]); t.push(a[i] <= a[j] ? a[i++] : a[j++]); }
      while (i <= mid) t.push(a[i++]); while (j <= hi) t.push(a[j++]);
      for (let k = 0; k < t.length; k++) { a[lo + k] = t[k]; c.sw++; yield f(a, { [lo + k]: 'sw' }, T('s_set', { v: t[k], i: lo + k }), null, null, [lo, hi]); }
    }
    yield* ms(0, a.length - 1);
  }
  function* quick(a, c) {
    function* qs(lo, hi) {
      if (lo >= hi) return; const p = a[hi]; let i = lo;
      yield f(a, { [hi]: 'pv' }, T('s_pivot', { v: p }), null, null, [lo, hi]);
      for (let j = lo; j < hi; j++) { c.cmp++; yield f(a, { [j]: 'cmp', [hi]: 'pv' }, T('s_cmp', { i: j, j: hi }), null, null, [lo, hi]); if (a[j] < p) { [a[i], a[j]] = [a[j], a[i]]; c.sw++; yield f(a, { [i]: 'sw', [j]: 'sw', [hi]: 'pv' }, T('s_swap', { i, j }), null, null, [lo, hi]); i++; } }
      [a[i], a[hi]] = [a[hi], a[i]]; c.sw++; yield f(a, { [i]: 'sw', [hi]: 'sw' }, T('s_swap', { i, j: hi }), null, null, [lo, hi]);
      yield* qs(lo, i - 1); yield* qs(i + 1, hi);
    }
    yield* qs(0, a.length - 1);
  }
  function* heap(a, c) {
    const n = a.length;
    function* sift(i, m) { for (;;) { let l = 2 * i + 1, r = l + 1, b = i; if (l < m) { c.cmp++; if (a[l] > a[b]) b = l; } if (r < m) { c.cmp++; if (a[r] > a[b]) b = r; } yield f(a, { [i]: 'pv', [l < m ? l : i]: 'cmp', [r < m ? r : i]: 'cmp' }, T('s_cmp', { i, j: b }), m); if (b === i) return; [a[i], a[b]] = [a[b], a[i]]; c.sw++; yield f(a, { [i]: 'sw', [b]: 'sw' }, T('s_swap', { i, j: b }), m); i = b; } }
    for (let i = (n >> 1) - 1; i >= 0; i--) yield* sift(i, n);
    for (let m = n - 1; m > 0; m--) { [a[0], a[m]] = [a[m], a[0]]; c.sw++; yield f(a, { 0: 'sw', [m]: 'sw' }, T('s_swap', { i: 0, j: m }), m); yield* sift(0, m); }
  }
  /* frame: copy of array, highlights, message; done = indexes >= doneFrom are final; lo = sorted prefix; rng = active range */
  function f(a, hl, msg, doneFrom, pre, rng) { return { a: a.slice(), hl, msg, doneFrom, pre, rng }; }
  const SORTS = { bubble, selection, insertion, shell, merge, quick, heap };
  function drawSort(fr, cnt) {
    const n = fr.a.length, W = 640, H = 220, bw = W / n, mx = Math.max(...fr.a);
    let b = '';
    fr.a.forEach((v, i) => {
      const h = Math.max(6, (v / mx) * (H - 40)), x = i * bw + 2, y = H - 20 - h;
      let cls = fr.hl[i] || '';
      if (!cls && (fr.final || (fr.doneFrom != null && i >= fr.doneFrom))) cls = 'done';
      if (!cls && fr.rng && (i < fr.rng[0] || i > fr.rng[1])) cls = 'dim';
      b += `<rect class="bar ${cls}" x="${x}" y="${y}" width="${bw - 4}" height="${h}" rx="3"/><text x="${x + (bw - 4) / 2}" y="${y - 4}" text-anchor="middle" font-size="12">${v}</text><text x="${x + (bw - 4) / 2}" y="${H - 5}" text-anchor="middle" font-size="10" opacity=".6">${i}</text>`;
    });
    return svg(W, H, b);
  }

  /* ---------------- 3D scenes (drawn by viz3d.js) ---------------- */
  const BOX = (key, p, sz, c, alpha) => ({ t: 'box', key, p, s: sz, c, alpha });
  const ROD = (key, a, b, r, c) => ({ t: 'rod', key, a, b, r, c });
  const CONE = (key, a, b, r, c) => ({ t: 'cone', key, a, b, r, c });
  const SPH = (key, p, r, c) => ({ t: 'sph', key, p, r, c });
  const LBL = (key, p, s, o) => ({ key, p, s: String(s), ...(o || {}) });
  /* an arrow from a to b: a rod and a cone at the end */
  function arrow(objs, key, a, b, c) { const d = [b[0] - a[0], b[1] - a[1], b[2] - a[2]], L = Math.hypot(...d) || 1, m = [b[0] - d[0] / L * .45, b[1] - d[1] / L * .45, b[2] - d[2] / L * .45]; objs.push(ROD(key + 'r', a, m, .07, c), CONE(key + 'c', m, b, .2, c)); }
  const floor = (w, d, x = 0, z = 0) => BOX('floor', [x, -.06, z - 1.6], [w + 2.5, .1, d + 5], C3.floor, .55);   /* deeper than the parts, so their shadows and reflections show */

  /* ---------------- player ---------------- */
  function player(el, opts) {
    el.innerHTML = `<div class="vh"><span class="vt">${T('viz')}: ${E(opts.title)}</span><span class="vmode"><button data-m="2d">2D</button><button data-m="3d">3D</button></span>${opts.controls || ''}
      <button class="btn pri vp">${T('play')}</button><button class="btn vs1">${T('step')}</button><button class="btn vn">${T('newData')}</button>
      <label class="spd" title="${T('speed')}"><span class="sl">⏱ ${T('speed')}:</span><small>${T('vslow')}</small><input type="range" class="vsp" min="1" max="10" value="5" aria-label="${T('speed')}"><small>${T('vfast')}</small></label></div><div class="stage"></div><div class="msg"></div><div class="cnt"></div>`;
    const stage = $('.stage', el), msg = $('.msg', el), cnt = $('.cnt', el), bp = $('.vp', el);
    let gen = null, timer = null, last = null, mode = (typeof store !== 'undefined' && store.get('vizmode', '2d')) || '2d', gl = null;
    const s2 = document.createElement('div'), s3 = document.createElement('div'); s3.className = 's3'; stage.append(s2, s3);
    const setMode = m => {
      if (m === '3d' && !gl && !(gl = V3.create(s3))) { $('.vmode button[data-m="3d"]', el).hidden = true; m = '2d'; }
      mode = m; if (typeof store !== 'undefined') store.set('vizmode', m);
      $$('.vmode button', el).forEach(b => b.classList.toggle('on', b.dataset.m === m));
      s2.hidden = m === '3d'; s3.hidden = m !== '3d';
      if (last) P.show(last);
    };
    $$('.vmode button', el).forEach(b => b.onclick = () => setMode(b.dataset.m));
    const P = {
      el, set(g) { this.pause(); gen = g; },
      show(fr) { last = fr; if (mode === '3d' && gl) gl.show(opts.draw3d(fr), fr.msg); else s2.innerHTML = opts.draw(fr); msg.textContent = fr.msg || ''; cnt.textContent = opts.count ? opts.count() : ''; },
      newScene() { if (gl) gl.reset(); },
      step() { if (!gen) { gen = opts.start(); if (!gen) return false; } const r = gen.next(); if (r.done) { gen = null; if (opts.end) this.show(opts.end(last)); this.pause(); return false; } this.show(r.value); return true; },
      play() { if (timer) return this.pause(); bp.textContent = T('pause'); const tick = () => { if (!P.step()) return; timer = setTimeout(tick, 1100 / (+$('.vsp', el).value) ** 1.35); }; tick(); },
      pause() { clearTimeout(timer); timer = null; bp.textContent = T('play'); },
      redraw() { if (last) this.show(last); },
    };
    bp.onclick = () => P.play();
    $('.vs1', el).onclick = () => { P.pause(); P.step(); };
    $('.vn', el).onclick = () => { P.pause(); gen = null; P.newScene(); opts.reset(); };
    setTimeout(() => setMode(mode), 0);
    const io = new IntersectionObserver(es => { if (!es[0].isIntersecting) P.pause(); });
    io.observe(el);
    return P;
  }

  function sortViz(el, algo) {
    let a = [], c = { cmp: 0, sw: 0 };
    const sel = `<select class="valg">${Object.keys(SORTS).map(k => `<option${k === algo ? ' selected' : ''}>${k}</option>`).join('')}</select>`;
    const P = player(el, {
      title: 'sort', controls: sel, draw: fr => drawSort(fr),
      draw3d: fr => {
        const n = fr.a.length, mx = Math.max(...fr.a), objs = [floor(n * 1.3 + 1.5, 3.2)], labels = [];
        fr.a.forEach((v, i) => {
          const h = Math.max(.25, v / mx * 8), x = (i - (n - 1) / 2) * 1.3;
          let cls = fr.hl[i] || '';
          if (!cls && (fr.final || (fr.doneFrom != null && i >= fr.doneFrom))) cls = 'done';
          if (!cls && fr.rng && (i < fr.rng[0] || i > fr.rng[1])) cls = 'dim';
          objs.push(BOX(i, [x, h / 2, 0], [1, h, 1], C3[cls] || C3.bar));
          labels.push(LBL(i, [x, h + .55, 0], v, { b: 1 }), { p: [x, -.1, 1], s: String(i), size: 10 });
        });
        return { objs, labels, fit: [0, 3.2, 0, n * 1.25 + 5] };
      },
      count: () => `${c.cmp} ${T('cmps')} · ${c.sw} ${algo === 'merge' || algo === 'insertion' || algo === 'shell' ? T('writes') : T('swaps')}`,
      start: () => { c = { cmp: 0, sw: 0 }; return SORTS[algo](a, c); },
      end: fr => ({ ...(fr || f(a, {}, '')), a: a.slice(), hl: {}, msg: T('s_done'), final: true, rng: null }),
      reset() { a = Array.from({ length: 14 }, () => rnd(5, 99)); c = { cmp: 0, sw: 0 }; P.show(f(a, {}, '')); },
    });
    $('.valg', el).onchange = e => { algo = e.target.value; P.set(null); P.show(f(a, {}, '')); };
    P.el.querySelector('.vt').textContent = T('viz') + ': sorting';
    $('.vn', el).click();
  }

  function searchViz(el) {
    let a = [], t = 0;
    const P = player(el, {
      title: 'binary search', controls: `<label class="tip">${T('target')} <input type="number" class="vtg"></label>`,
      draw: fr => {
        const n = a.length, bw = 640 / n; let b = '';
        a.forEach((v, i) => {
          const out = fr.lo != null && (i < fr.lo || i > fr.hi);
          const cls = i === fr.found ? 'ok' : i === fr.mid ? 'on' : out ? 'dim' : '';
          b += `<rect class="box ${cls}" x="${i * bw + 2}" y="40" width="${bw - 4}" height="40" rx="5"/><text x="${i * bw + bw / 2}" y="66" text-anchor="middle" font-size="15">${v}</text><text x="${i * bw + bw / 2}" y="96" text-anchor="middle" font-size="10" opacity=".6">${i}</text>`;
          const lab = [i === fr.lo && 'lo', i === fr.mid && 'mid', i === fr.hi && 'hi'].filter(Boolean).join(',');
          if (lab) b += `<text class="lbl" x="${i * bw + bw / 2}" y="30" text-anchor="middle">${lab}</text>`;
        });
        return svg(640, 110, b);
      },
      draw3d: fr => {
        const n = a.length, objs = [floor(n * 1.3 + 1.5, 3)], labels = [];
        a.forEach((v, i) => {
          const x = (i - (n - 1) / 2) * 1.3, out = fr.lo != null && (i < fr.lo || i > fr.hi);
          const c = i === fr.found ? C3.ok : i === fr.mid ? C3.on : out ? C3.dim : C3.box;
          objs.push(BOX(i, [x, .5, 0], [1.1, 1, 1.1], c));
          labels.push({ p: [x, .5, .75], s: String(v), b: 1, in: 1 }, { p: [x, -.1, 1.1], s: String(i), size: 10 });
          const lab = [i === fr.lo && 'lo', i === fr.mid && 'mid', i === fr.hi && 'hi'].filter(Boolean).join(',');
          if (lab) labels.push({ p: [x, 2.9, 0], s: lab, acc: 1, b: 1 });
        });
        if (fr.mid != null) { const x = (fr.mid - (n - 1) / 2) * 1.3; objs.push(ROD('pm', [x, 2.6, 0], [x, 1.9, 0], .07, C3.ar), CONE('pc', [x, 1.9, 0], [x, 1.2, 0], .22, C3.ar)); }
        return { objs, labels, fit: [0, .8, 0, n * 1.15 + 4] };
      },
      start: function* () {
        t = +$('.vtg', el).value; let lo = 0, hi = a.length - 1;
        while (lo <= hi) {
          const m = (lo + hi) >> 1;
          yield { lo, hi, mid: m, msg: T('s_mid', { lo, hi, m, v: a[m] }) };
          if (a[m] === t) { yield { lo, hi, mid: m, found: m, msg: T('s_found', { t, m }) }; return; }
          if (a[m] < t) { lo = m + 1; yield { lo, hi, msg: `${a[m]} < ${t}: ${T('s_right')}` }; } else { hi = m - 1; yield { lo, hi, msg: `${a[m]} > ${t}: ${T('s_left')}` }; }
        }
        yield { lo: 1, hi: 0, msg: T('s_nf', { t }) };
      },
      reset() { const s = new Set(); while (s.size < 15) s.add(rnd(1, 99)); a = [...s].sort((x, y) => x - y); $('.vtg', el).value = Math.random() < .75 ? a[rnd(0, 14)] : rnd(1, 99); P.show({ msg: '' }); },
    });
    $('.vn', el).click();
  }

  /* ---------------- linked list ---------------- */
  function listViz(el, op) {
    let nodes = [], head = null, uid = 0;
    const order = () => { const o = []; let p = head, k = 0; while (p != null && k++ < 50) { o.push(p); p = nodes.find(n => n.id === p).next; } return o; };
    const P = player(el, {
      title: 'linked list', controls: `<input type="number" class="vv" value="${rnd(1, 99)}" title="${T('value')}"><select class="vop"><option value="insert">${T('insert')} (head)</option><option value="tail">${T('insert')} (tail)</option><option value="delete">${T('del')}</option><option value="reverse">${T('reverse')}</option></select>`,
      draw: fr => {
        const ids = fr.layout, W = Math.max(640, ids.length * 92 + 120), y = 60; let b = ARROW;
        const x = i => 50 + i * 92;
        b += `<text class="lbl" x="6" y="${y + 5}">head</text>`;
        if (fr.head != null) { const hi = ids.indexOf(fr.head); b += `<path class="ar" marker-end="url(#ah)" d="M38 ${y}C40 ${y - 30} ${x(hi) + 20} ${y - 42} ${x(hi) + 22} ${y - 18}"/>`; }
        ids.forEach((id, i) => {
          const n = fr.nodes.find(q => q.id === id); if (!n) return;
          const cls = fr.hl[id] || '';
          b += `<rect class="box ${cls}" x="${x(i)}" y="${y - 18}" width="44" height="36" rx="5"/><rect class="box ${cls}" x="${x(i) + 44}" y="${y - 18}" width="18" height="36" rx="3"/><text x="${x(i) + 22}" y="${y + 5}" text-anchor="middle" font-size="15">${n.v}</text>`;
          if (n.next == null) b += `<text x="${x(i) + 53}" y="${y + 4}" text-anchor="middle" font-size="11">∅</text>`;
          else { const j = ids.indexOf(n.next); if (j > i) b += `<path class="ar" marker-end="url(#ah)" d="M${x(i) + 56} ${y}L${x(j) - 3} ${y}"/>`; else b += `<path class="ar" marker-end="url(#ah)" d="M${x(i) + 50} ${y + 18}C${x(i) + 40} ${y + 60} ${x(j) + 30} ${y + 60} ${x(j) + 22} ${y + 20}"/>`; }
          const labs = Object.entries(fr.ptr || {}).filter(([, v]) => v === id).map(([k]) => k).join(', ');
          if (labs) b += `<text class="lbl" x="${x(i) + 30}" y="${y + 40}" text-anchor="middle">${labs}</text>`;
        });
        const nul = Object.entries(fr.ptr || {}).filter(([, v]) => v === null).map(([k]) => k).join(', ');
        if (nul) b += `<text class="lbl" x="${x(ids.length) + 10}" y="${y + 5}">${nul} = NULL</text>`;
        return svg(W, 120, b);
      },
      draw3d: fr => {
        const ids = fr.layout, n = ids.length, X = i => (i - (n - 1) / 2) * 3.2, objs = [floor(n * 3.2 + 3, 3.5)], labels = [];
        ids.forEach((id, i) => {
          const nd = fr.nodes.find(q => q.id === id); if (!nd) return;
          const x = X(i), c = C3[fr.hl[id]] || C3.box;
          objs.push(BOX('n' + id, [x - .25, .6, 0], [1.4, 1.2, 1.2], c), BOX('p' + id, [x + .75, .6, 0], [.55, 1.2, 1.2], c));
          labels.push(LBL('v' + id, [x - .25, .6, .75], nd.v, { b: 1, size: 15, in: 1 }));
          if (nd.next == null) { objs.push(BOX('z' + id, [x + .75, .6, .62], [.35, .35, .05], '444444')); }
          else {
            const j = ids.indexOf(nd.next), xj = X(j);
            if (j > i) arrow(objs, 'a' + id, [x + 1.05, .6, 0], [xj - .95, .6, 0], C3.ar);
            else { objs.push(ROD('u' + id, [x + .75, 1.2, 0], [x + .75, 2.2, 0], .07, C3.ar), ROD('w' + id, [x + .75, 2.2, 0], [xj - .25, 2.2, 0], .07, C3.ar)); objs.push(CONE('d' + id, [xj - .25, 2.2, 0], [xj - .25, 1.25, 0], .22, C3.ar)); }
          }
          const labs = Object.entries(fr.ptr || {}).filter(([, v]) => v === id).map(([k]) => k).join(', ');
          if (labs) labels.push(LBL('l' + id, [x, -.45, .9], labs, { acc: 1, b: 1 }));
        });
        if (fr.head != null) { const hx = X(ids.indexOf(fr.head)); arrow(objs, 'head', [hx - 2.1, .6, 1.6], [hx - .95, .6, .4], C3.tree); labels.push(LBL('head', [hx - 2.4, .6, 1.8], 'head', { acc: 1, b: 1 })); }
        const nul = Object.entries(fr.ptr || {}).filter(([, v]) => v === null).map(([k]) => k).join(', ');
        if (nul) labels.push({ p: [X(n) - .8, .6, 0], s: nul + ' = NULL', acc: 1 });
        return { objs, labels, fit: [0, .8, 0, Math.max(9, n * 3.4 + 2)] };
      },
      start: function* () {
        const v = +$('.vv', el).value, k = $('.vop', el).value, lay = order();
        const S = (hl, msg, ptr, l) => ({ nodes: nodes.map(n => ({ ...n })), head, hl, msg, ptr, layout: l || lay });
        if (k === 'insert' || k === 'tail') {
          const nn = { id: ++uid, v, next: null };
          if (k === 'insert') { nodes.push(nn); const l2 = [nn.id, ...lay]; yield S({ [nn.id]: 'on' }, T('l_ins', { v }) + ': malloc', {}, l2); nn.next = head; yield S({ [nn.id]: 'on' }, 'node->next = head', {}, l2); head = nn.id; yield S({ [nn.id]: 'ok' }, 'head = node', {}, l2); }
          else {
            nodes.push(nn); const l2 = [...lay, nn.id];
            yield S({ [nn.id]: 'on' }, T('l_ins', { v }) + ': malloc', {}, l2);
            if (head == null) { head = nn.id; yield S({ [nn.id]: 'ok' }, 'head = node', {}, l2); }
            else { let p = head; for (;;) { yield S({ [p]: 'on' }, T('l_walk'), { cur: p }, l2); const pn = nodes.find(q => q.id === p); if (pn.next == null) { pn.next = nn.id; break; } p = pn.next; } yield S({ [nn.id]: 'ok' }, 'cur->next = node', { cur: p }, l2); }
          }
        } else if (k === 'delete') {
          let prev = null, cur = head;
          while (cur != null) {
            const c = nodes.find(q => q.id === cur);
            yield S({ [cur]: c.v === v ? 'bad' : 'on' }, c.v === v ? T('l_del', { v }) : T('l_walk'), { prev, cur });
            if (c.v === v) { if (prev == null) head = c.next; else nodes.find(q => q.id === prev).next = c.next; yield S({ [cur]: 'bad' }, T('l_link'), { prev, cur }); nodes = nodes.filter(q => q.id !== cur); yield S({}, 'free(cur)', {}, order()); return; }
            prev = cur; cur = c.next;
          }
          yield S({}, T('l_none', { v }), { prev, cur: null });
        } else {
          let prev = null, cur = head;
          yield S({}, T('l_rev'), { prev, cur });
          while (cur != null) {
            const c = nodes.find(q => q.id === cur), nx = c.next;
            yield S({ [cur]: 'on' }, 'next = cur->next', { prev, cur, next: nx });
            c.next = prev; yield S({ [cur]: 'ok' }, 'cur->next = prev', { prev, cur, next: nx });
            prev = cur; cur = nx; yield S({}, 'prev = cur; cur = next', { prev, cur, next: nx });
          }
          head = prev; yield S({}, 'head = prev', { prev, cur });
        }
        yield { nodes: nodes.map(n => ({ ...n })), head, hl: {}, msg: T('l_done'), layout: order() };
        $('.vv', el).value = rnd(1, 99);
      },
      reset() { uid = 0; nodes = []; const k = rnd(3, 5); for (let i = 0; i < k; i++) nodes.push({ id: ++uid, v: rnd(1, 99), next: null }); nodes.forEach((n, i) => n.next = nodes[i + 1] ? nodes[i + 1].id : null); head = nodes[0].id; P.show({ nodes, head, hl: {}, msg: '', layout: order() }); },
    });
    $('.vop', el).value = op === 'delete' ? 'delete' : op === 'reverse' ? 'reverse' : 'tail';
    $('.vn', el).click();
  }

  /* ---------------- stack and queue ---------------- */
  function sqViz(el, kind) {
    let a = [];
    const isQ = kind === 'queue';
    const P = player(el, {
      title: kind, controls: `<input type="number" class="vv" value="${rnd(1, 99)}"><select class="vop"><option value="in">${isQ ? T('enqueue') : T('push')}</option><option value="out">${isQ ? T('dequeue') : T('pop')}</option></select>`,
      draw: fr => {
        let b = '';
        if (!isQ) { fr.a.forEach((v, i) => { const y = 200 - (i + 1) * 34; b += `<rect class="box ${i === fr.a.length - 1 && fr.hl ? fr.hl : ''}" x="270" y="${y}" width="100" height="30" rx="5"/><text x="320" y="${y + 20}" text-anchor="middle" font-size="15">${v}</text>`; }); b += `<path class="ar" d="M262 20V204H378V20"/>`; if (fr.a.length) b += `<text class="lbl" x="390" y="${200 - fr.a.length * 34 + 20}">← top</text>`; return svg(640, 214, b); }
        fr.a.forEach((v, i) => { const x = 40 + i * 56; b += `<rect class="box ${(fr.hlI === i) ? fr.hl : ''}" x="${x}" y="40" width="50" height="40" rx="5"/><text x="${x + 25}" y="66" text-anchor="middle" font-size="15">${v}</text>`; });
        if (fr.a.length) { b += `<text class="lbl" x="${65}" y="30" text-anchor="middle">front</text><text class="lbl" x="${40 + (fr.a.length - 1) * 56 + 25}" y="100" text-anchor="middle">rear</text>`; }
        return svg(640, 110, b);
      },
      draw3d: fr => {
        const objs = [], labels = [];
        if (!isQ) {
          objs.push(floor(5, 4), BOX('wl', [-1.85, 3, 0], [.12, 6, 2.6], C3.dim, .5), BOX('wr', [1.85, 3, 0], [.12, 6, 2.6], C3.dim, .5));
          fr.a.forEach((v, i) => { const y = .3 + i * .62, top = i === fr.a.length - 1; objs.push(BOX('s' + i, [0, y, 0], [3.3, .5, 2.2], top && fr.hl ? C3[fr.hl] : C3.bar)); labels.push({ p: [0, y, 1.25], s: String(v), b: 1, in: 1 }); });
          if (fr.a.length) labels.push({ p: [2.9, .3 + (fr.a.length - 1) * .62, 0], s: '← top', acc: 1, b: 1 });
          return { objs, labels, fit: [0, 2.6, 0, 11] };
        }
        const n = Math.max(fr.a.length, 4), X = i => (i - (n - 1) / 2) * 1.6;
        objs.push(floor(n * 1.6 + 2, 3));
        fr.a.forEach((v, i) => { objs.push(BOX('q' + i, [X(i), .6, 0], [1.3, 1.2, 1.3], fr.hlI === i && fr.hl ? C3[fr.hl] : C3.bar)); labels.push({ p: [X(i), .6, .8], s: String(v), b: 1, in: 1 }); });
        if (fr.a.length) { labels.push({ p: [X(0), 1.8, 0], s: 'front', acc: 1, b: 1 }, { p: [X(fr.a.length - 1), -.3, 1.1], s: 'rear', acc: 1, b: 1 }); }
        return { objs, labels, fit: [0, .8, 0, n * 1.4 + 5] };
      },
      start: function* () {
        const v = +$('.vv', el).value, k = $('.vop', el).value;
        if (k === 'in') { a.push(v); yield { a: a.slice(), hl: 'on', hlI: a.length - 1, msg: T(isQ ? 'q_en' : 'st_push', { v }) }; $('.vv', el).value = rnd(1, 99); }
        else if (!a.length) yield { a: [], msg: T(isQ ? 'q_empty' : 'st_empty') };
        else if (isQ) { yield { a: a.slice(), hl: 'bad', hlI: 0, msg: T('q_de', { v: a[0] }) }; const x = a.shift(); yield { a: a.slice(), msg: T('q_de', { v: x }) }; }
        else { yield { a: a.slice(), hl: 'bad', msg: T('st_pop', { v: a[a.length - 1] }) }; const x = a.pop(); yield { a: a.slice(), msg: T('st_pop', { v: x }) }; }
      },
      reset() { a = Array.from({ length: 3 }, () => rnd(1, 99)); P.show({ a: a.slice(), msg: '' }); },
    });
    $('.vn', el).click();
  }

  /* ---------------- binary search tree ---------------- */
  function treeViz(el, mode) {
    let root = null;
    const ins = (n, v) => { if (!n) return { v, l: null, r: null }; if (v < n.v) n.l = ins(n.l, v); else if (v > n.v) n.r = ins(n.r, v); return n; };
    const layout = () => { const pos = new Map(); let i = 0; const walk = (n, d) => { if (!n) return; walk(n.l, d + 1); pos.set(n, { x: i++, d }); walk(n.r, d + 1); }; walk(root, 0); return pos; };
    const P = player(el, {
      title: 'BST', controls: `<input type="number" class="vv" value="${rnd(1, 99)}"><select class="vop"><option value="insert">${T('insert')}</option><option value="inorder">${T('inorder')}</option><option value="preorder">${T('preorder')}</option><option value="postorder">${T('postorder')}</option><option value="level">${T('level')}</option></select>`,
      draw: fr => {
        const pos = layout(), n = pos.size, W = Math.max(640, n * 44 + 40), dx = (W - 40) / Math.max(1, n), H = 60 + Math.max(1, ...[...pos.values()].map(p => p.d + 1)) * 58;
        const X = p => 20 + dx * (p.x + .5), Y = p => 34 + p.d * 58;
        let b = '';
        for (const [nd, p] of pos) for (const c of [nd.l, nd.r]) if (c) { const q = pos.get(c); b += `<line class="edge" x1="${X(p)}" y1="${Y(p)}" x2="${X(q)}" y2="${Y(q)}"/>`; }
        for (const [nd, p] of pos) b += `<circle class="node ${fr.hl.get(nd) || ''}" cx="${X(p)}" cy="${Y(p)}" r="17"/><text x="${X(p)}" y="${Y(p) + 5}" text-anchor="middle" font-size="13">${nd.v}</text>`;
        if (fr.out) b += `<text x="20" y="${H - 10}" font-size="14">${T('t_order')}: ${fr.out.join(' ')}</text>`;
        return svg(W, H, b);
      },
      draw3d: fr => {
        const pos = layout(), n = pos.size, objs = [], labels = [], D = Math.max(1, ...[...pos.values()].map(p => p.d + 1));
        const P = p => [(p.x - (n - 1) / 2) * 1.6, (D - 1 - p.d) * 2 + 1.3, 0];
        for (const [nd, p] of pos) for (const c of [nd.l, nd.r]) if (c) objs.push(ROD('e' + c.v, P(p), P(pos.get(c)), .09, C3.edge));
        for (const [nd, p] of pos) { const q = P(p); objs.push(SPH('n' + nd.v, q, .62, C3[fr.hl.get(nd)] || C3.node)); labels.push(LBL('t' + nd.v, q, nd.v, { b: 1, in: 1 })); }
        objs.push(floor(n * 1.6 + 2, 3, 0, 0));
        if (fr.out) labels.push({ p: [0, .3, 2], s: T('t_order') + ': ' + fr.out.join(' '), acc: 1, b: 1 });
        return { objs, labels, fit: [0, D - 1 + 1.6, 0, Math.max(10, n * 1.5 + 4, (D - 1) * 4.6 + 6)], pitch: .25 };
      },
      start: function* () {
        const k = $('.vop', el).value, hl = new Map();
        if (k === 'insert') {
          const v = +$('.vv', el).value; let n = root;
          while (n) { hl.set(n, 'on'); if (v === n.v) { yield { hl: new Map(hl), msg: T('t_dup', { v }) }; return; } yield { hl: new Map(hl), msg: T('t_go', { v, k: n.v, d: v < n.v ? '← left' : 'right →' }).replace(`${v} < ${n.v}? `, v < n.v ? `${v} < ${n.v}: ` : `${v} > ${n.v}: `) }; hl.set(n, 'seen'); n = v < n.v ? n.l : n.r; }
          root = ins(root, v);
          const pos = layout(); for (const [nd] of pos) if (nd.v === v) hl.set(nd, 'done');
          yield { hl: new Map(hl), msg: T('t_ins', { v }) }; $('.vv', el).value = rnd(1, 99); return;
        }
        const out = [];
        function* visit(n) { hl.set(n, 'on'); out.push(n.v); yield { hl: new Map(hl), out: out.slice(), msg: T('t_visit', { v: n.v }) }; hl.set(n, 'done'); }
        function* rec(n) { if (!n) return; if (k === 'preorder') yield* visit(n); hl.set(n, hl.get(n) || 'seen'); yield* rec(n.l); if (k === 'inorder') yield* visit(n); yield* rec(n.r); if (k === 'postorder') yield* visit(n); }
        if (k === 'level') { const q = root ? [root] : []; while (q.length) { const n = q.shift(); yield* visit(n); if (n.l) q.push(n.l); if (n.r) q.push(n.r); } }
        else yield* rec(root);
        yield { hl: new Map(hl), out, msg: T('t_order') + ': ' + out.join(' ') };
      },
      reset() { root = null; const s = new Set(); while (s.size < 8) s.add(rnd(1, 99)); for (const v of s) root = ins(root, v); P.show({ hl: new Map(), msg: '' }); },
    });
    $('.vop', el).value = mode === 'insert' ? 'insert' : 'inorder';
    $('.vn', el).click();
  }

  /* ---------------- graphs ---------------- */
  function graphViz(el, algo) {
    let G = null;
    const P = player(el, {
      title: 'graph', controls: `<select class="valg"><option value="bfs">BFS</option><option value="dfs">DFS</option><option value="dijkstra">Dijkstra</option></select><label class="tip">${T('g_start')} <select class="vst"></select></label>`,
      draw: fr => {
        let b = '';
        G.e.forEach(([u, v, w], i) => { const A = G.p[u], B = G.p[v]; b += `<line class="edge ${fr.ein && fr.ein.has(i) ? 'tree' : ''} ${fr.eon === i ? 'on' : ''}" x1="${A[0]}" y1="${A[1]}" x2="${B[0]}" y2="${B[1]}"/>`; if (algo === 'dijkstra') b += `<text x="${(A[0] + B[0]) / 2 + 4}" y="${(A[1] + B[1]) / 2 - 4}" font-size="12" opacity=".8">${w}</text>`; });
        G.p.forEach((p, i) => { b += `<circle class="node ${fr.st[i] || ''}" cx="${p[0]}" cy="${p[1]}" r="18"/><text x="${p[0]}" y="${p[1] + 5}" text-anchor="middle" font-size="14">${i}</text>`; if (fr.dist) b += `<text class="lbl" x="${p[0]}" y="${p[1] - 24}" text-anchor="middle">${fr.dist[i] === Infinity ? '∞' : fr.dist[i]}</text>`; });
        if (fr.list) b += `<text x="430" y="250" font-size="13">${E(fr.listName)}: [${fr.list.join(', ')}]</text>`;
        if (fr.order) b += `<text x="430" y="272" font-size="13">${E(T('t_order'))}: ${fr.order.join(' ')}</text>`;
        return svg(640, 285, b);
      },
      draw3d: fr => {
        const objs = [floor(20, 15, 0, 0)], labels = [], Q = p => [(p[0] - 200) / 20, .7, (p[1] - 140) / 20];
        G.e.forEach(([u, v, w], i) => { const A = Q(G.p[u]), B = Q(G.p[v]); objs.push(ROD('e' + i, A, B, fr.eon === i ? .16 : fr.ein && fr.ein.has(i) ? .13 : .07, fr.eon === i ? C3.on : fr.ein && fr.ein.has(i) ? C3.tree : C3.edge)); if (algo === 'dijkstra') labels.push({ p: [(A[0] + B[0]) / 2, 1.1, (A[2] + B[2]) / 2], s: String(w), size: 12 }); });
        G.p.forEach((p, i) => { const q = Q(p); objs.push(SPH('v' + i, q, .7, C3[fr.st[i]] || C3.node)); labels.push({ p: q, s: String(i), b: 1, size: 15, in: 1 }); if (fr.dist) labels.push({ p: [q[0], q[1] + 1.3, q[2]], s: fr.dist[i] === Infinity ? '∞' : String(fr.dist[i]), acc: 1, b: 1 }); });
        if (fr.list) labels.push({ p: [0, 0, -8.9], s: fr.listName + ': [' + fr.list.join(', ') + ']', b: 1 });
        if (fr.order) labels.push({ p: [0, 0, -10.3], s: T('t_order') + ': ' + fr.order.join(' '), b: 1 });
        return { objs, labels, fit: [0, 0, 1, 21], pitch: .85, yaw: 0 };
      },
      start: function* () {
        const s = +$('.vst', el).value, n = G.p.length, adj = Array.from({ length: n }, () => []);
        G.e.forEach(([u, v, w], i) => { adj[u].push([v, w, i]); adj[v].push([u, w, i]); }); adj.forEach(l => l.sort((a, b) => a[0] - b[0]));
        const st = {}, ein = new Set(), order = [];
        const F = (msg, x) => ({ st: { ...st }, ein: new Set(ein), order: order.slice(), msg, ...x });
        if (algo === 'bfs') {
          const q = [s]; st[s] = 'seen'; yield F(T('g_push', { v: s }), { list: q.slice(), listName: T('g_queue') });
          while (q.length) { const u = q.shift(); st[u] = 'on'; order.push(u); yield F(T('g_visit', { v: u }), { list: q.slice(), listName: T('g_queue') }); for (const [v, , i] of adj[u]) if (!st[v]) { st[v] = 'seen'; ein.add(i); q.push(v); yield F(T('g_push', { v }), { list: q.slice(), listName: T('g_queue'), eon: i }); } st[u] = 'done'; }
        } else if (algo === 'dfs') {
          const stack = [];
          function* dfs(u) { st[u] = 'on'; order.push(u); stack.push(u); yield F(T('g_visit', { v: u }), { list: stack.slice(), listName: T('g_stack') }); for (const [v, , i] of adj[u]) if (!st[v]) { ein.add(i); yield F(`${u} → ${v}`, { list: stack.slice(), listName: T('g_stack'), eon: i }); yield* dfs(v); st[u] = 'on'; } st[u] = 'done'; stack.pop(); yield F(`return from ${u}`, { list: stack.slice(), listName: T('g_stack') }); }
          yield* dfs(s);
        } else {
          const dist = Array(n).fill(Infinity), par = Array(n).fill(-1); dist[s] = 0; const done = new Set();
          yield F(T('g_relax', { v: s, d: 0 }), { dist: dist.slice() });
          for (;;) {
            let u = -1; for (let i = 0; i < n; i++) if (!done.has(i) && dist[i] < Infinity && (u < 0 || dist[i] < dist[u])) u = i;
            if (u < 0) break; done.add(u); st[u] = 'on'; order.push(u);
            yield F(T('g_visit', { v: u }) + ` (dist ${dist[u]})`, { dist: dist.slice() });
            for (const [v, w, i] of adj[u]) if (!done.has(v) && dist[u] + w < dist[v]) { dist[v] = dist[u] + w; if (par[v] >= 0) ein.delete(par[v]); par[v] = i; ein.add(i); st[v] = 'seen'; yield F(T('g_relax', { v, d: dist[v] }), { dist: dist.slice(), eon: i }); }
            st[u] = 'done';
          }
          yield F(T('g_done'), { dist: dist.slice() }); return;
        }
        yield F(T('g_done'));
      },
      reset() {
        const n = 8, p = [];
        for (let i = 0; i < n; i++) { const a = (i / n) * Math.PI * 2 - Math.PI / 2; p.push([200 + 160 * Math.cos(a) + rnd(-15, 15), 140 + 110 * Math.sin(a) + rnd(-10, 10)]); }
        const e = [], has = (u, v) => e.some(([a, b]) => (a === u && b === v) || (a === v && b === u));
        for (let i = 1; i < n; i++) { const j = rnd(0, i - 1); e.push([j, i, rnd(1, 9)]); }
        for (let k = 0; k < 4; k++) { const u = rnd(0, n - 1), v = rnd(0, n - 1); if (u !== v && !has(u, v)) e.push([u, v, rnd(1, 9)]); }
        G = { p, e };
        $('.vst', el).innerHTML = p.map((_, i) => `<option>${i}</option>`).join('');
        P.show({ st: {}, msg: '' });
      },
    });
    $('.valg', el).value = algo; $('.valg', el).onchange = e => { algo = e.target.value; P.set(null); P.show({ st: {}, msg: '' }); };
    $('.vn', el).click();
  }

  return {
    mount(el, k) {
      if (el.dataset.on) return; el.dataset.on = 1;
      const [kind, sub] = k.split(':');
      try {
        if (kind === 'sort') sortViz(el, sub || 'bubble');
        else if (kind === 'search') searchViz(el);
        else if (kind === 'list') listViz(el, sub);
        else if (kind === 'stack' || kind === 'queue') sqViz(el, kind);
        else if (kind === 'tree') treeViz(el, sub);
        else if (kind === 'graph') graphViz(el, sub || 'bfs');
      } catch (e) { el.textContent = ''; console.error(e); }
    },
  };
})();
