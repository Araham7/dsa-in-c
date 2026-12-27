/* DSA-in-C book: a small 3D engine (WebGL, no library) for the 3D view of the visualizers.
   A scene is a list of boxes, rods (cylinders between two points), spheres and cones, plus text labels.
   Drag to turn, wheel or pinch to zoom; changes between frames are animated. MIT License. */
'use strict';
const V3 = (() => {
  /* ---------- matrices (column-major) ---------- */
  const I4 = () => [1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1];
  function mul(a, b) { const o = new Array(16); for (let c = 0; c < 4; c++) for (let r = 0; r < 4; r++) o[c * 4 + r] = a[r] * b[c * 4] + a[4 + r] * b[c * 4 + 1] + a[8 + r] * b[c * 4 + 2] + a[12 + r] * b[c * 4 + 3]; return o; }
  function persp(fov, asp, n, f) { const t = 1 / Math.tan(fov / 2); return [t / asp, 0, 0, 0, 0, t, 0, 0, 0, 0, (f + n) / (n - f), -1, 0, 0, 2 * f * n / (n - f), 0]; }
  const sub = (a, b) => [a[0] - b[0], a[1] - b[1], a[2] - b[2]], dot = (a, b) => a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
  const crs = (a, b) => [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]], nrm = a => { const l = Math.hypot(...a) || 1; return [a[0] / l, a[1] / l, a[2] / l]; };
  function look(e, t, u) { const z = nrm(sub(e, t)), x = nrm(crs(u, z)), y = crs(z, x); return [x[0], y[0], z[0], 0, x[1], y[1], z[1], 0, x[2], y[2], z[2], 0, -dot(x, e), -dot(y, e), -dot(z, e), 1]; }
  /* model matrix: position p, scale s, optional rotation r (3x3 columns) */
  function model(p, s, r) { const R = r || [1, 0, 0, 0, 1, 0, 0, 0, 1]; return [R[0] * s[0], R[1] * s[0], R[2] * s[0], 0, R[3] * s[1], R[4] * s[1], R[5] * s[1], 0, R[6] * s[2], R[7] * s[2], R[8] * s[2], 0, p[0], p[1], p[2], 1]; }
  /* rotation that turns the y axis to the direction d */
  function alignY(d) {
    const y = nrm(d), ref = Math.abs(y[1]) < .99 ? [0, 1, 0] : [1, 0, 0];
    const x = nrm(crs(ref, y)), z = crs(x, y); return [x[0], x[1], x[2], y[0], y[1], y[2], z[0], z[1], z[2]];
  }
  /* ---------- meshes: position + normal ---------- */
  function boxM() {
    const v = [], F = [[0, 1, 0], [0, -1, 0], [1, 0, 0], [-1, 0, 0], [0, 0, 1], [0, 0, -1]];
    for (const n of F) {
      const a = n[0] ? [0, 1, 0] : [1, 0, 0], b = crs(n, a), c = (u, w) => [n[0] * .5 + a[0] * u + b[0] * w, n[1] * .5 + a[1] * u + b[1] * w, n[2] * .5 + a[2] * u + b[2] * w];
      for (const [u, w] of [[-.5, -.5], [.5, -.5], [.5, .5], [-.5, -.5], [.5, .5], [-.5, .5]]) v.push(...c(u, w), ...n);
    }
    return v;
  }
  function cylM(seg, cone) {   /* along y from 0 to 1, radius 1 */
    const v = [], V = (x, y, z, n) => v.push(x, y, z, ...n);
    for (let i = 0; i < seg; i++) {
      const a0 = i / seg * Math.PI * 2, a1 = (i + 1) / seg * Math.PI * 2, c0 = Math.cos(a0), s0 = Math.sin(a0), c1 = Math.cos(a1), s1 = Math.sin(a1);
      if (cone) { const n0 = nrm([c0, .7, s0]), n1 = nrm([c1, .7, s1]), nm = nrm([(c0 + c1) / 2, .7, (s0 + s1) / 2]); V(c0, 0, s0, n0); V(0, 1, 0, nm); V(c1, 0, s1, n1); }
      else {
        const n0 = [c0, 0, s0], n1 = [c1, 0, s1];
        V(c0, 0, s0, n0); V(c1, 0, s1, n1); V(c1, 1, s1, n1); V(c0, 0, s0, n0); V(c1, 1, s1, n1); V(c0, 1, s0, n0);
        V(0, 1, 0, [0, 1, 0]); V(c1, 1, s1, [0, 1, 0]); V(c0, 1, s0, [0, 1, 0]);
      }
      V(0, 0, 0, [0, -1, 0]); V(c0, 0, s0, [0, -1, 0]); V(c1, 0, s1, [0, -1, 0]);
    }
    return v;
  }
  function sphM(n) {
    const v = [], P = (i, j) => { const t = i / n * Math.PI, p = j / n * Math.PI * 2; return [Math.sin(t) * Math.cos(p), Math.cos(t), Math.sin(t) * Math.sin(p)]; };
    for (let i = 0; i < n; i++) for (let j = 0; j < n; j++) { const a = P(i, j), b = P(i + 1, j), c = P(i + 1, j + 1), d = P(i, j + 1); for (const q of [a, b, c, a, c, d]) v.push(...q, ...q); }
    return v;
  }

  const VS = `attribute vec3 p;attribute vec3 n;uniform mat4 M,VP;varying vec3 vn,vw;void main(){vec4 w=M*vec4(p,1.);vw=w.xyz;vn=mat3(M)*n;gl_Position=VP*w;}`;
  const FS = `precision mediump float;varying vec3 vn,vw;uniform vec3 C,E;uniform float A;void main(){vec3 N=normalize(vn);if(!gl_FrontFacing)N=-N;vec3 L=normalize(vec3(.45,.9,.6)),V=normalize(E-vw),Hh=normalize(L+V);
float d=max(dot(N,L),0.),f=max(dot(N,normalize(vec3(-.6,.3,-.5))),0.)*.25,s=pow(max(dot(N,Hh),0.),40.)*.35;gl_FragColor=vec4(min(C*(.58+.48*d+f)+s*.6,vec3(1.)),A);}`;

  const hex = c => { const m = c.match(/\w\w/g); return m.map(x => parseInt(x, 16) / 255); };

  function create(host) {
    host.innerHTML = '<div class="v3"><canvas class="gl"></canvas><canvas class="tx"></canvas><span class="v3h">⟲ drag · zoom</span></div>';
    const cv = host.querySelector('.gl'), tx = host.querySelector('.tx'), g = cv.getContext('webgl', { antialias: true, alpha: true });
    if (!g) { host.innerHTML = '<p class="errs">WebGL is not available in this browser.</p>'; return null; }
    const sh = (t, s) => { const o = g.createShader(t); g.shaderSource(o, s); g.compileShader(o); return o; };
    const pr = g.createProgram(); g.attachShader(pr, sh(g.VERTEX_SHADER, VS)); g.attachShader(pr, sh(g.FRAGMENT_SHADER, FS)); g.linkProgram(pr); g.useProgram(pr);
    const loc = { p: g.getAttribLocation(pr, 'p'), n: g.getAttribLocation(pr, 'n'), M: g.getUniformLocation(pr, 'M'), VP: g.getUniformLocation(pr, 'VP'), C: g.getUniformLocation(pr, 'C'), E: g.getUniformLocation(pr, 'E'), A: g.getUniformLocation(pr, 'A') };
    const mesh = d => { const b = g.createBuffer(); g.bindBuffer(g.ARRAY_BUFFER, b); g.bufferData(g.ARRAY_BUFFER, new Float32Array(d), g.STATIC_DRAW); return { b, n: d.length / 6 }; };
    const MS = { box: mesh(boxM()), rod: mesh(cylM(18)), cone: mesh(cylM(18, true)), sph: mesh(sphM(16)) };
    g.enable(g.DEPTH_TEST); g.enable(g.BLEND); g.blendFunc(g.SRC_ALPHA, g.ONE_MINUS_SRC_ALPHA);
    const cam = { yaw: -.5, pitch: .42, dist: 1, tgt: [0, 0, 0], auto: true };
    let scene = { objs: [], labels: [] }, from = new Map(), last = new Map(), t0 = 0, raf = 0;

    function frame(now) {
      raf = 0;
      const r = Math.min(2, devicePixelRatio || 1), w = cv.clientWidth, h = cv.clientHeight;
      if (!w) return;
      if (cv.width !== Math.round(w * r)) { cv.width = tx.width = Math.round(w * r); }
      if (cv.height !== Math.round(h * r)) { cv.height = tx.height = Math.round(h * r); }
      const k = Math.min(1, (now - t0) / 260), e = k * (2 - k);
      const E = [cam.tgt[0] + cam.dist * Math.cos(cam.pitch) * Math.sin(cam.yaw), cam.tgt[1] + cam.dist * Math.sin(cam.pitch), cam.tgt[2] + cam.dist * Math.cos(cam.pitch) * Math.cos(cam.yaw)];
      const VP = mul(persp(.75, w / h, .1, 400), look(E, cam.tgt, [0, 1, 0]));
      g.viewport(0, 0, cv.width, cv.height); g.clearColor(0, 0, 0, 0); g.clear(g.COLOR_BUFFER_BIT | g.DEPTH_BUFFER_BIT);
      g.uniformMatrix4fv(loc.VP, false, VP); g.uniform3fv(loc.E, E);
      const lerp = (a, b) => b.map((x, i) => a ? a[i] + (x - a[i]) * e : x);
      const cur = new Map();
      for (const o of scene.objs) {
        const was = o.key != null ? from.get(o.key) : null, q = { ...o };
        for (const f of ['p', 's', 'a', 'b']) if (o[f]) q[f] = lerp(was && was[f], o[f]);
        if (o.key != null) cur.set(o.key, q);
        let M, m;
        if (o.t === 'box') { m = MS.box; M = model(q.p, q.s); }
        else if (o.t === 'sph') { m = MS.sph; M = model(q.p, [q.r, q.r, q.r]); }
        else { const d = sub(q.b, q.a), L = Math.hypot(...d); if (L < 1e-6) continue; m = o.t === 'cone' ? MS.cone : MS.rod; M = model(q.a, [q.r, L, q.r], alignY(d)); }
        g.bindBuffer(g.ARRAY_BUFFER, m.b);
        g.vertexAttribPointer(loc.p, 3, g.FLOAT, false, 24, 0); g.enableVertexAttribArray(loc.p);
        g.vertexAttribPointer(loc.n, 3, g.FLOAT, false, 24, 12); g.enableVertexAttribArray(loc.n);
        g.uniformMatrix4fv(loc.M, false, M); g.uniform3fv(loc.C, hex(o.c)); g.uniform1f(loc.A, o.alpha || 1);
        g.drawArrays(g.TRIANGLES, 0, m.n);
      }
      /* labels: projected to the screen and drawn on a 2D canvas */
      const x = tx.getContext('2d'); x.setTransform(r, 0, 0, r, 0, 0); x.clearRect(0, 0, w, h);
      const ink = getComputedStyle(host).getPropertyValue('--ink') || '#222', acc = getComputedStyle(host).getPropertyValue('--acc2') || '#1f6f7d';
      x.textAlign = 'center'; x.textBaseline = 'middle';
      for (const l of scene.labels) {
        const P = l.key != null && from.get('L' + l.key) ? lerp(from.get('L' + l.key), l.p) : l.p;
        if (l.key != null) cur.set('L' + l.key, P);
        const c = [0, 1, 2, 3].map(i => VP[i] * P[0] + VP[4 + i] * P[1] + VP[8 + i] * P[2] + VP[12 + i]);
        if (c[3] <= 0) continue;
        const sx = (c[0] / c[3] * .5 + .5) * w, sy = (1 - (c[1] / c[3] * .5 + .5)) * h;
        x.font = `${l.b ? 600 : 500} ${l.size || 13}px ui-monospace, Menlo, Consolas, monospace`;
        x.fillStyle = l.acc ? acc : ink; x.fillText(l.s, sx, sy);
      }
      last = cur;
      if (k < 1) raf = requestAnimationFrame(frame);
    }
    const draw = () => { if (!raf) raf = requestAnimationFrame(frame); };
    /* turn and zoom with mouse, finger or wheel */
    let drag = null, pinch = null;
    cv.addEventListener('pointerdown', e => { drag = [e.clientX, e.clientY]; cam.auto = false; cv.setPointerCapture(e.pointerId); });
    cv.addEventListener('pointermove', e => { if (!drag || pinch) return; cam.yaw -= (e.clientX - drag[0]) * .008; cam.pitch = Math.max(-.2, Math.min(1.45, cam.pitch + (e.clientY - drag[1]) * .006)); drag = [e.clientX, e.clientY]; t0 = 0; draw(); });
    cv.addEventListener('pointerup', () => { drag = null; });
    cv.addEventListener('wheel', e => { e.preventDefault(); cam.dist = Math.max(cam.min || 3, Math.min(cam.max || 200, cam.dist * (e.deltaY > 0 ? 1.1 : .9))); t0 = 0; draw(); }, { passive: false });
    cv.addEventListener('touchmove', e => { if (e.touches.length === 2) { e.preventDefault(); const d = Math.hypot(e.touches[0].clientX - e.touches[1].clientX, e.touches[0].clientY - e.touches[1].clientY); if (pinch) { cam.dist = Math.max(cam.min || 3, Math.min(cam.max || 200, cam.dist * pinch / d)); t0 = 0; draw(); } pinch = d; } }, { passive: false });
    cv.addEventListener('touchend', () => { pinch = null; });
    new ResizeObserver(draw).observe(cv);
    return {
      /* sc: { objs, labels, fit: [cx, cy, cz, size] } */
      show(sc) {
        from = last;
        scene = sc; t0 = performance.now();
        if (sc.fit && (cam.auto || !cam.fitted)) { cam.tgt = [sc.fit[0], sc.fit[1], sc.fit[2]]; cam.dist = sc.fit[3]; cam.min = sc.fit[3] * .3; cam.max = sc.fit[3] * 4; cam.fitted = true; if (sc.yaw != null) cam.yaw = sc.yaw; if (sc.pitch != null) cam.pitch = sc.pitch; }
        draw();
      },
      reset() { from = new Map(); last = new Map(); cam.auto = true; cam.fitted = false; },
    };
  }
  return { create };
})();

/* colours of the 3D view, the same meaning as in 2D */
const C3 = { bar: '1f6f7d', cmp: 'f4c95d', sw: 'd0453b', done: '43a047', pv: '8e44ad', dim: 'b9bfc3', box: 'eae6dc', on: 'f4c95d', ok: '8bc34a', bad: 'ef7a6f', node: 'eae6dc', seen: '80cbc4', edge: '8d8a82', tree: '1f6f7d', ar: '6d6a62', floor: 'd8d3c4' };
