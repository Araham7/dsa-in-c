/* DSA-in-C book: a small 3D engine (WebGL 1, no library) for the 3D view of the visualizers.
   A scene is a list of boxes, rods (cylinders between two points), spheres and cones, plus text labels.
   Light: physically based shading (GGX), soft shadows from a shadow map, a reflective floor with a grid.
   Moves between steps are animated (easing, swaps jump in an arc, new parts grow, highlighted parts glow).
   Controls: drag to turn, two fingers or right-drag to move, pinch or wheel to zoom, double-tap to reset,
   and Top / Front / Side buttons. Frame rate is limited and lowered on slow devices. MIT License. */
'use strict';
const V3 = (() => {
  /* ---------- matrices (column-major) ---------- */
  function mul(a, b) { const o = new Array(16); for (let c = 0; c < 4; c++) for (let r = 0; r < 4; r++) o[c * 4 + r] = a[r] * b[c * 4] + a[4 + r] * b[c * 4 + 1] + a[8 + r] * b[c * 4 + 2] + a[12 + r] * b[c * 4 + 3]; return o; }
  function persp(fov, asp, n, f) { const t = 1 / Math.tan(fov / 2); return [t / asp, 0, 0, 0, 0, t, 0, 0, 0, 0, (f + n) / (n - f), -1, 0, 0, 2 * f * n / (n - f), 0]; }
  function ortho(r, n, f) { return [1 / r, 0, 0, 0, 0, 1 / r, 0, 0, 0, 0, -2 / (f - n), 0, 0, 0, -(f + n) / (f - n), 1]; }
  const sub = (a, b) => [a[0] - b[0], a[1] - b[1], a[2] - b[2]], dot = (a, b) => a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
  const crs = (a, b) => [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]], nrm = a => { const l = Math.hypot(...a) || 1; return [a[0] / l, a[1] / l, a[2] / l]; };
  function look(e, t, u) { const z = nrm(sub(e, t)), x = nrm(crs(u, z)), y = crs(z, x); return [x[0], y[0], z[0], 0, x[1], y[1], z[1], 0, x[2], y[2], z[2], 0, -dot(x, e), -dot(y, e), -dot(z, e), 1]; }
  function model(p, s, r) { const R = r || [1, 0, 0, 0, 1, 0, 0, 0, 1]; return [R[0] * s[0], R[1] * s[0], R[2] * s[0], 0, R[3] * s[1], R[4] * s[1], R[5] * s[1], 0, R[6] * s[2], R[7] * s[2], R[8] * s[2], 0, p[0], p[1], p[2], 1]; }
  function alignY(d) {   /* rotation that turns the y axis to the direction d */
    const y = nrm(d), ref = Math.abs(y[1]) < .99 ? [0, 1, 0] : [1, 0, 0];
    const x = nrm(crs(ref, y)), z = crs(x, y); return [x[0], x[1], x[2], y[0], y[1], y[2], z[0], z[1], z[2]];
  }
  /* ---------- meshes: position + normal ---------- */
  function boxM() {   /* a box with slightly rounded look: bevelled normals at the edges are not needed at this size */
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

  /* ---------- shaders ---------- */
  const PREC = '#ifdef GL_FRAGMENT_PRECISION_HIGH\nprecision highp float;\n#else\nprecision mediump float;\n#endif\n';
  /* depth from the light, packed into RGBA (WebGL 1 has no depth texture everywhere) */
  const DVS = `attribute vec3 p;attribute vec3 n;uniform mat4 M,LVP;varying float z;void main(){vec4 q=LVP*M*vec4(p,1.);z=q.z*.5+.5;gl_Position=q;}`;
  const DFS = PREC + `varying float z;void main(){vec4 e=fract(z*vec4(1.,255.,65025.,16581375.));e-=e.yzww*vec4(1./255.,1./255.,1./255.,0.);gl_FragColor=e;}`;
  const VS = `attribute vec3 p;attribute vec3 n;uniform mat4 M,VP,LVP;varying vec3 vn,vw;varying vec4 vl;void main(){vec4 w=M*vec4(p,1.);vw=w.xyz;vn=mat3(M)*n;vl=LVP*w;gl_Position=VP*w;}`;
  const FS = PREC + `varying vec3 vn,vw;varying vec4 vl;
uniform vec3 C,E,L,Sky,Gnd,Gc;uniform float A,Rg,Mt,Em,Fl,Sf,Rf,Fy,Tx;uniform sampler2D SM;
const float PI=3.14159265;
float un(vec4 c){return dot(c,vec4(1.,1./255.,1./65025.,1./16581375.));}
float sh(){if(Sf<.5)return 1.;vec3 q=vl.xyz/vl.w*.5+.5;if(q.x<0.||q.x>1.||q.y<0.||q.y>1.)return 1.;float s=0.,b=.0015;
for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++){s+=q.z-b>un(texture2D(SM,q.xy+vec2(float(i),float(j))*Tx))?0.:1.;}return s/9.;}
void main(){vec3 N=normalize(vn);if(!gl_FrontFacing)N=-N;vec3 V=normalize(E-vw),H=normalize(L+V);
vec3 al=pow(C,vec3(2.2));float r=Rg,m=Mt;
float g=0.;if(Fl>.5){vec2 d=abs(fract(vw.xz+.5)-.5);g=1.-smoothstep(.012,.035,min(d.x,d.y));g*=1.-smoothstep(6.,22.,length(vw.xz));al=mix(al,pow(Gc,vec3(2.2)),g*.7);r=.35;}
float nl=max(dot(N,L),0.),nv=max(dot(N,V),1e-3),nh=max(dot(N,H),0.),vh=max(dot(V,H),0.);
float a=r*r,a2=a*a,dn=nh*nh*(a2-1.)+1.,D=a2/(PI*dn*dn),k=(r+1.)*(r+1.)/8.,G=nv/(nv*(1.-k)+k)*nl/(nl*(1.-k)+k);
vec3 F0=mix(vec3(.04),al,m),F=F0+(1.-F0)*pow(1.-vh,5.);
vec3 spec=D*G*F/(4.*nv*nl+1e-3),kd=(1.-F)*(1.-m);
float s=sh();
vec3 amb=mix(pow(Gnd,vec3(2.2)),pow(Sky,vec3(2.2)),N.y*.5+.5);
vec3 fr=F0+(1.-F0)*pow(1.-nv,5.);
vec3 c=(kd*al/PI+spec)*nl*s*3.2+amb*al*(.55+.45*s)*(1.-m*.6)+fr*pow(Sky,vec3(2.2))*.18*(1.-r);
c+=al*Em*1.4+al*pow(1.-nv,2.)*Em*2.2;
c=c*(2.51*c+.03)/(c*(2.43*c+.59)+.14);c=pow(clamp(c,0.,1.),vec3(1./2.2));
float o=A;if(Rf>.5){o*=.42*exp(-(Fy-vw.y)*.55);}
gl_FragColor=vec4(c,o);}`;

  const hex = c => { const m = c.match(/\w\w/g); return m.map(x => parseInt(x, 16) / 255); };
  const GLOW = new Set(['f4c95d', 'd0453b', '8e44ad', 'ef7a6f']);
  const easeIO = t => t < .5 ? 4 * t * t * t : 1 - Math.pow(-2 * t + 2, 3) / 2;
  const easeBack = t => { const c = 1.6; return 1 + (c + 1) * Math.pow(t - 1, 3) + c * Math.pow(t - 1, 2); };
  const t3 = k => (typeof T === 'function' ? T(k) : k);

  function create(host) {
    host.innerHTML = '<div class="v3"><canvas class="gl"></canvas><canvas class="tx"></canvas><div class="v3b">'
      + ['top', 'front', 'side'].map(v => `<button data-v="${v}">${t3('v_' + v)}</button>`).join('')
      + `<button data-v="reset" title="${t3('v_reset')}">⟲</button></div><span class="v3h">${t3('v3_hint')}</span></div>`;
    const box = host.querySelector('.v3'), cv = host.querySelector('.gl'), tx = host.querySelector('.tx');
    const g = cv.getContext('webgl', { antialias: true, alpha: true, stencil: true, premultipliedAlpha: false });
    if (!g) { host.innerHTML = ''; return null; }
    const sh = (t, s) => { const o = g.createShader(t); g.shaderSource(o, s); g.compileShader(o); return o; };
    function prog(vs, fs, names) {
      const pr = g.createProgram(); g.attachShader(pr, sh(g.VERTEX_SHADER, vs)); g.attachShader(pr, sh(g.FRAGMENT_SHADER, fs)); g.linkProgram(pr);
      if (!g.getProgramParameter(pr, g.LINK_STATUS)) return null;
      const u = { pr, p: g.getAttribLocation(pr, 'p'), n: g.getAttribLocation(pr, 'n') };
      for (const k of names) u[k] = g.getUniformLocation(pr, k);
      return u;
    }
    const P = prog(VS, FS, ['M', 'VP', 'LVP', 'C', 'E', 'L', 'Sky', 'Gnd', 'Gc', 'A', 'Rg', 'Mt', 'Em', 'Fl', 'Sf', 'Rf', 'Fy', 'Tx', 'SM']);
    const D = prog(DVS, DFS, ['M', 'LVP']);
    if (!P || !D) { host.innerHTML = ''; return null; }
    const mesh = d => { const b = g.createBuffer(); g.bindBuffer(g.ARRAY_BUFFER, b); g.bufferData(g.ARRAY_BUFFER, new Float32Array(d), g.STATIC_DRAW); return { b, n: d.length / 6 }; };
    const MS = { box: mesh(boxM()), rod: mesh(cylM(20)), cone: mesh(cylM(20, true)), sph: mesh(sphM(22)) };
    const stencil = (g.getParameter(g.STENCIL_BITS) || 0) > 0;
    const mq = q => !!(window.matchMedia && matchMedia(q).matches), coarse = mq('(pointer: coarse)'), still = mq('(prefers-reduced-motion: reduce)');
    /* quality: lowered once if frames are slow */
    const Q = { dpr: Math.min(coarse ? 1.5 : 2, devicePixelRatio || 1), smap: coarse ? 1024 : 2048, refl: stencil, slow: 0, low: false };
    let fbo = null, stex = null;
    function shadowMap() {
      if (fbo) { g.deleteFramebuffer(fbo); g.deleteTexture(stex); }
      stex = g.createTexture(); g.bindTexture(g.TEXTURE_2D, stex);
      g.texImage2D(g.TEXTURE_2D, 0, g.RGBA, Q.smap, Q.smap, 0, g.RGBA, g.UNSIGNED_BYTE, null);
      for (const [k, v] of [[g.TEXTURE_MIN_FILTER, g.NEAREST], [g.TEXTURE_MAG_FILTER, g.NEAREST], [g.TEXTURE_WRAP_S, g.CLAMP_TO_EDGE], [g.TEXTURE_WRAP_T, g.CLAMP_TO_EDGE]]) g.texParameteri(g.TEXTURE_2D, k, v);
      const rb = g.createRenderbuffer(); g.bindRenderbuffer(g.RENDERBUFFER, rb); g.renderbufferStorage(g.RENDERBUFFER, g.DEPTH_COMPONENT16, Q.smap, Q.smap);
      fbo = g.createFramebuffer(); g.bindFramebuffer(g.FRAMEBUFFER, fbo);
      g.framebufferTexture2D(g.FRAMEBUFFER, g.COLOR_ATTACHMENT0, g.TEXTURE_2D, stex, 0); g.framebufferRenderbuffer(g.FRAMEBUFFER, g.DEPTH_ATTACHMENT, g.RENDERBUFFER, rb);
      if (g.checkFramebufferStatus(g.FRAMEBUFFER) !== g.FRAMEBUFFER_COMPLETE) { fbo = null; }
      g.bindFramebuffer(g.FRAMEBUFFER, null);
    }
    shadowMap();
    g.enable(g.DEPTH_TEST); g.enable(g.BLEND); g.blendFunc(g.SRC_ALPHA, g.ONE_MINUS_SRC_ALPHA);

    const LD = nrm([.5, 1, .55]);
    const cam = { yaw: -.5, pitch: .42, dist: 10, tgt: [0, 0, 0] }, home = { yaw: -.5, pitch: .42, dist: 10, tgt: [0, 0, 0] };
    let goal = null, userMoved = false;
    let scene = { objs: [], labels: [] }, from = new Map(), last = new Map(), t0 = -1e9, raf = 0, msg = '', lastT = 0, visible = true;
    const DUR = still ? 1 : 460;

    function bind(u, m) {
      g.bindBuffer(g.ARRAY_BUFFER, m.b);
      g.vertexAttribPointer(u.p, 3, g.FLOAT, false, 24, 0); g.enableVertexAttribArray(u.p);
      if (u.n >= 0) { g.vertexAttribPointer(u.n, 3, g.FLOAT, false, 24, 12); g.enableVertexAttribArray(u.n); }
    }
    /* one object at time e of the step animation: its mesh and model matrix */
    function place(o, now, e) {
      const was = o.key != null ? from.get(o.key) : null, q = { ...o };
      const lerp = (a, b) => b.map((x, i) => a ? a[i] + (x - a[i]) * e : x);
      for (const f of ['p', 's', 'a', 'b']) if (o[f]) q[f] = lerp(was && was[f], o[f]);
      q.col = lerp(was && was.col, hex(o.c));
      if (o.r != null) q.r = was && was.r != null ? was.r + (o.r - was.r) * e : o.r;
      if (was && o.p && was.p) {   /* a part that moves sideways jumps in an arc */
        const d = Math.hypot(o.p[0] - was.p[0], o.p[2] - was.p[2]);
        if (d > .4 && o.key !== 'floor') q.p = [q.p[0], q.p[1] + Math.sin(Math.PI * e) * Math.min(2.6, .5 + d * .45), q.p[2]];
      }
      let grow = 1;
      if (!was && from.size && o.key !== 'floor') grow = Math.max(.001, easeBack(e));
      if (o.gone) grow = Math.max(.001, 1 - e);
      const glow = GLOW.has(o.c) && !still;
      const pulse = glow ? .5 + .5 * Math.sin(now / 1000 * 4.2) : 0;
      let M, m;
      if (o.t === 'box') { m = MS.box; M = model(q.p, q.s.map(v => v * grow)); }
      else if (o.t === 'sph') { m = MS.sph; const r = q.r * grow * (1 + pulse * .07); M = model(q.p, [r, r, r]); }
      else { const b = grow < 1 ? lerp(q.a, q.b).map((v, i) => q.a[i] + (q.b[i] - q.a[i]) * grow) : q.b, d = sub(b, q.a), L = Math.hypot(...d); if (L < 1e-6) return null; m = o.t === 'cone' ? MS.cone : MS.rod; M = model(q.a, [q.r, L, q.r], alignY(d)); }
      return { o, q, m, M, glow, em: glow ? .22 + pulse * .3 : 0 };
    }
    function material(o) {
      if (o.key === 'floor') return [.6, 0];
      if (o.t === 'rod' || o.t === 'cone') return [.35, .55];
      if (o.t === 'sph') return [.28, .1];
      return [.42, .05];
    }
    function dark() { return document.documentElement.dataset.theme === 'dark'; }

    function frame(now) {
      raf = 0;
      if (!visible) return;
      const w = cv.clientWidth, h = cv.clientHeight;
      if (!w) return;
      const r = Q.dpr;
      if (cv.width !== Math.round(w * r) || cv.height !== Math.round(h * r)) { cv.width = tx.width = Math.round(w * r); cv.height = tx.height = Math.round(h * r); }
      const k = Math.min(1, (now - t0) / DUR), e = easeIO(k);
      /* camera glides to a chosen view */
      if (goal) {
        const f = .16; let done = true;
        for (const key of ['yaw', 'pitch', 'dist']) { cam[key] += (goal[key] - cam[key]) * f; if (Math.abs(goal[key] - cam[key]) > 1e-3 * Math.max(1, Math.abs(goal[key]))) done = false; }
        cam.tgt = cam.tgt.map((v, i) => { const n = v + (goal.tgt[i] - v) * f; if (Math.abs(goal.tgt[i] - n) > 1e-3) done = false; return n; });
        if (done) { Object.assign(cam, { yaw: goal.yaw, pitch: goal.pitch, dist: goal.dist, tgt: goal.tgt.slice() }); goal = null; }
      }
      /* a narrow screen (phone held upright) sees less from side to side, so the camera steps back */
      const dd = cam.dist * Math.pow(Math.max(1, 1.75 / (w / h)), .6);
      const E = [cam.tgt[0] + dd * Math.cos(cam.pitch) * Math.sin(cam.yaw), cam.tgt[1] + dd * Math.sin(cam.pitch), cam.tgt[2] + dd * Math.cos(cam.pitch) * Math.cos(cam.yaw)];
      const VP = mul(persp(.75, w / h, .1, 500), look(E, cam.tgt, [0, 1, 0]));
      const R = home.dist * .62 + 2, C0 = home.tgt, LE = [C0[0] + LD[0] * R * 2, C0[1] + LD[1] * R * 2, C0[2] + LD[2] * R * 2];
      const LVP = mul(ortho(R, .1, R * 4), look(LE, C0, [0, 0, -1]));

      /* objects of this step, the ones that left fade out */
      const cur = new Map(), items = [];
      for (const o of scene.objs) { const it = place(o, now, e); if (!it) continue; items.push(it); if (o.key != null) cur.set(o.key, it.q); }
      if (k < 1) for (const [key, q] of from) if (!cur.has(key) && !String(key).startsWith('L') && q.t) { const it = place({ ...q, c: q.c, gone: 1, key: null }, now, e); if (it) items.push(it); }
      const floorIt = items.find(it => it.o.key === 'floor'), solid = items.filter(it => it !== floorIt && (it.o.alpha || 1) >= 1), clear = items.filter(it => it !== floorIt && (it.o.alpha || 1) < 1);
      const fy = floorIt ? floorIt.q.p[1] + floorIt.q.s[1] / 2 : 0;
      const dk = dark();

      /* 1. shadow map */
      if (fbo) {
        g.bindFramebuffer(g.FRAMEBUFFER, fbo); g.viewport(0, 0, Q.smap, Q.smap); g.clearColor(1, 1, 1, 1); g.clear(g.COLOR_BUFFER_BIT | g.DEPTH_BUFFER_BIT);
        g.useProgram(D.pr); g.uniformMatrix4fv(D.LVP, false, LVP); g.disable(g.BLEND);
        for (const it of solid) { bind(D, it.m); g.uniformMatrix4fv(D.M, false, it.M); g.drawArrays(g.TRIANGLES, 0, it.m.n); }
        g.enable(g.BLEND); g.bindFramebuffer(g.FRAMEBUFFER, null);
      }
      /* 2. main pass */
      g.viewport(0, 0, cv.width, cv.height); g.clearColor(0, 0, 0, 0); g.clearStencil(0);
      g.clear(g.COLOR_BUFFER_BIT | g.DEPTH_BUFFER_BIT | g.STENCIL_BUFFER_BIT);
      g.useProgram(P.pr);
      g.uniformMatrix4fv(P.VP, false, VP); g.uniformMatrix4fv(P.LVP, false, LVP); g.uniform3fv(P.E, E); g.uniform3fv(P.L, LD);
      g.uniform3fv(P.Sky, dk ? [.42, .56, .62] : [.93, .96, 1]); g.uniform3fv(P.Gnd, dk ? [.12, .16, .18] : [.62, .58, .5]);
      g.uniform3fv(P.Gc, dk ? [.36, .55, .6] : [.55, .52, .45]); g.uniform1f(P.Fy, fy); g.uniform1f(P.Tx, 1 / Q.smap);
      g.activeTexture(g.TEXTURE0); g.bindTexture(g.TEXTURE_2D, stex); g.uniform1i(P.SM, 0);
      const drawIt = (it, o = {}) => {
        const [rg, mt] = material(it.o);
        bind(P, it.m); g.uniformMatrix4fv(P.M, false, o.M || it.M);
        let col = it.q.col; if (it.o.key === 'floor') col = dk ? [.13, .25, .28] : [.86, .83, .76];
        g.uniform3fv(P.C, col); g.uniform1f(P.A, it.o.key === 'floor' ? (Q.refl ? (dk ? .72 : .8) : .9) : (it.o.alpha || 1));
        g.uniform1f(P.Rg, rg); g.uniform1f(P.Mt, mt); g.uniform1f(P.Em, it.em); g.uniform1f(P.Fl, it.o.key === 'floor' ? 1 : 0);
        g.uniform1f(P.Sf, o.refl || !fbo ? 0 : 1); g.uniform1f(P.Rf, o.refl ? 1 : 0);
        g.drawArrays(g.TRIANGLES, 0, it.m.n);
      };
      if (floorIt && Q.refl) {
        /* floor into the stencil, then the mirrored scene only where the floor is */
        g.enable(g.STENCIL_TEST); g.stencilFunc(g.ALWAYS, 1, 255); g.stencilOp(g.KEEP, g.KEEP, g.REPLACE);
        g.colorMask(false, false, false, false); g.depthMask(false); drawIt(floorIt); g.colorMask(true, true, true, true); g.depthMask(true);
        g.stencilFunc(g.EQUAL, 1, 255); g.stencilOp(g.KEEP, g.KEEP, g.KEEP); g.frontFace(g.CW);
        const MR = [1, 0, 0, 0, 0, -1, 0, 0, 0, 0, 1, 0, 0, 2 * fy, 0, 1];
        for (const it of solid) drawIt(it, { M: mul(MR, it.M), refl: 1 });
        g.frontFace(g.CCW); g.disable(g.STENCIL_TEST); g.clear(g.DEPTH_BUFFER_BIT);
      }
      if (floorIt) { g.depthMask(false); drawIt(floorIt); g.depthMask(true); }
      for (const it of solid) drawIt(it);
      g.depthMask(false); for (const it of clear) drawIt(it); g.depthMask(true);

      /* 3. labels on a 2D canvas, far ones first, each on a small rounded card */
      const x = tx.getContext('2d'); x.setTransform(r, 0, 0, r, 0, 0); x.clearRect(0, 0, w, h);
      const cs = getComputedStyle(host), ink = cs.getPropertyValue('--ink').trim() || (dk ? '#e8efe9' : '#222'), acc = cs.getPropertyValue('--acc2').trim() || (dk ? '#7fd3dd' : '#1f6f7d'), card = dk ? 'rgba(15,44,51,.82)' : 'rgba(255,255,255,.84)';
      x.textAlign = 'center'; x.textBaseline = 'middle';
      const L = [];
      for (const l of scene.labels) {
        const wasL = l.key != null ? from.get('L' + l.key) : null, Pp = wasL ? wasL.map((v, i) => v + (l.p[i] - v) * e) : l.p;
        if (l.key != null) cur.set('L' + l.key, l.p);
        const c = [0, 1, 2, 3].map(i => VP[i] * Pp[0] + VP[4 + i] * Pp[1] + VP[8 + i] * Pp[2] + VP[12 + i]);
        if (c[3] <= 0) continue;
        L.push({ l, sx: (c[0] / c[3] * .5 + .5) * w, sy: (1 - (c[1] / c[3] * .5 + .5)) * h, z: c[3], fade: wasL || !from.size ? 1 : e });
      }
      L.sort((a, b) => b.z - a.z);
      const ref = dd;
      for (const { l, sx, sy, z, fade } of L) {
        const sz = Math.round((l.size || 13) * Math.max(.78, Math.min(1.3, ref / z)));
        x.font = `${l.b ? 700 : 500} ${sz}px ui-monospace, Menlo, Consolas, monospace`;
        x.globalAlpha = fade;
        if (l.in) { x.lineJoin = 'round'; x.lineWidth = sz * .32; x.strokeStyle = card; x.strokeText(l.s, sx, sy + .5); }
        else if ((l.size || 13) > 10) {
          const tw = x.measureText(l.s).width + sz * .9, th = sz * 1.45;
          x.shadowColor = 'rgba(0,0,0,.18)'; x.shadowBlur = 6; x.shadowOffsetY = 1.5;
          x.fillStyle = card; rr(x, sx - tw / 2, sy - th / 2, tw, th, th / 2); x.fill();
          x.shadowColor = 'transparent';
          if (l.acc) { x.strokeStyle = acc; x.lineWidth = 1.2; x.stroke(); }
        }
        x.fillStyle = l.acc ? acc : ink; x.fillText(l.s, sx, sy + .5);
      }
      x.globalAlpha = 1;
      if (msg) {   /* the step, at the top */
        x.font = `600 13px system-ui, sans-serif`;
        const tw = Math.min(w - 20, x.measureText(msg).width + 24), th = 26;
        x.shadowColor = 'rgba(0,0,0,.2)'; x.shadowBlur = 8; x.fillStyle = card; rr(x, (w - tw) / 2, 10, tw, th, 13); x.fill(); x.shadowColor = 'transparent';
        x.fillStyle = ink; x.fillText(msg, w / 2, 23, w - 34);
      }
      last = cur; if (k >= 1) from = new Map(cur);

      /* frame rate: full speed while something moves, 30 per second for glowing parts, none when still */
      const dt = lastT ? now - lastT : 16; lastT = now;
      if (!Q.low && (k < 1 || goal)) { Q.slow = dt > 34 ? Q.slow + 1 : Math.max(0, Q.slow - 1); if (Q.slow > 24) lower(); }
      const glowing = items.some(it => it.glow);
      if (k < 1 || goal || drag) raf = requestAnimationFrame(frame);
      else if (glowing) { lastT = 0; setTimeout(() => { if (!raf) raf = requestAnimationFrame(frame); }, Q.low ? 66 : 33); }
    }
    function rr(x, a, b, w, h, r) { x.beginPath(); x.moveTo(a + r, b); x.arcTo(a + w, b, a + w, b + h, r); x.arcTo(a + w, b + h, a, b + h, r); x.arcTo(a, b + h, a, b, r); x.arcTo(a, b, a + w, b, r); x.closePath(); }
    function lower() { Q.low = true; Q.dpr = 1; Q.smap = 512; Q.refl = false; shadowMap(); }
    const draw = () => { if (!raf) raf = requestAnimationFrame(frame); };

    /* ---------- controls ---------- */
    const ptr = new Map(); let drag = null, tapT = 0, tapP = null, moved = 0;
    const pan = (dx, dy) => {
      const s = cam.dist * .0016 * (900 / Math.max(300, cv.clientHeight)), cy = Math.cos(cam.yaw), sy = Math.sin(cam.yaw), sp = Math.sin(cam.pitch);
      const right = [cy, 0, -sy], up = [-sy * sp, Math.cos(cam.pitch), -cy * sp];
      cam.tgt = cam.tgt.map((v, i) => v - right[i] * dx * s + up[i] * dy * s);
    };
    const zoom = f => { cam.dist = Math.max(home.dist * .25, Math.min(home.dist * 4, cam.dist * f)); };
    const two = () => { const [a, b] = [...ptr.values()]; return { d: Math.hypot(a.x - b.x, a.y - b.y), m: [(a.x + b.x) / 2, (a.y + b.y) / 2] }; };
    cv.addEventListener('contextmenu', e => e.preventDefault());
    cv.addEventListener('pointerdown', e => {
      cv.setPointerCapture(e.pointerId); ptr.set(e.pointerId, { x: e.clientX, y: e.clientY }); goal = null; userMoved = true; moved = 0; box.classList.add('used');
      drag = ptr.size === 2 ? { two: two() } : { x: e.clientX, y: e.clientY, pan: e.button === 2 || e.button === 1 || e.shiftKey };
      draw();
    });
    cv.addEventListener('pointermove', e => {
      if (!ptr.has(e.pointerId) || !drag) return;
      ptr.set(e.pointerId, { x: e.clientX, y: e.clientY });
      if (ptr.size >= 2 && drag.two) {
        const t = two(); zoom(drag.two.d / Math.max(1, t.d)); pan(t.m[0] - drag.two.m[0], t.m[1] - drag.two.m[1]); drag.two = t; moved += 10;
      } else if (ptr.size === 1 && drag.x != null) {
        const dx = e.clientX - drag.x, dy = e.clientY - drag.y; moved += Math.abs(dx) + Math.abs(dy);
        if (drag.pan) pan(dx, dy); else { cam.yaw -= dx * .008; cam.pitch = Math.max(-.15, Math.min(1.48, cam.pitch + dy * .006)); }
        drag.x = e.clientX; drag.y = e.clientY;
      }
      draw();
    });
    const up = e => {
      ptr.delete(e.pointerId);
      if (ptr.size === 1) { const [p] = [...ptr.values()]; drag = { x: p.x, y: p.y, pan: false }; }
      else if (!ptr.size) {
        drag = null;
        if (moved < 6 && e.type === 'pointerup') {   /* a double tap or double click puts the view back */
          const now = performance.now();
          if (now - tapT < 320 && tapP && Math.hypot(e.clientX - tapP[0], e.clientY - tapP[1]) < 30) { toView('reset'); tapT = 0; }
          else { tapT = now; tapP = [e.clientX, e.clientY]; }
        }
      }
      draw();
    };
    cv.addEventListener('pointerup', up); cv.addEventListener('pointercancel', up);
    cv.addEventListener('wheel', e => { e.preventDefault(); goal = null; userMoved = true; zoom(e.deltaY > 0 ? 1.1 : .9); draw(); }, { passive: false });
    function toView(v) {
      const d = home.dist;
      goal = v === 'top' ? { yaw: 0, pitch: 1.48, dist: d * 1.05, tgt: home.tgt.slice() }
        : v === 'front' ? { yaw: 0, pitch: .06, dist: d, tgt: home.tgt.slice() }
          : v === 'side' ? { yaw: -Math.PI / 2, pitch: .18, dist: d, tgt: home.tgt.slice() }
            : { yaw: home.yaw, pitch: home.pitch, dist: home.dist, tgt: home.tgt.slice() };
      if (v === 'reset') userMoved = false;
      draw();
    }
    host.querySelectorAll('.v3b button').forEach(b => b.onclick = () => toView(b.dataset.v));
    new ResizeObserver(draw).observe(cv);
    new IntersectionObserver(es => { visible = es[0].isIntersecting; if (visible) draw(); }).observe(box);
    document.addEventListener('visibilitychange', () => { visible = !document.hidden; if (visible) draw(); });
    new MutationObserver(draw).observe(document.documentElement, { attributes: true, attributeFilter: ['data-theme'] });
    return {
      /* sc: { objs, labels, fit: [cx, cy, cz, size], yaw?, pitch? }; m: the step in words */
      show(sc, m) {
        from = last; scene = sc; msg = m || ''; t0 = performance.now();
        if (sc.fit) {
          Object.assign(home, { tgt: [sc.fit[0], sc.fit[1], sc.fit[2]], dist: sc.fit[3] * 1.06, yaw: sc.yaw != null ? sc.yaw : -.5, pitch: sc.pitch != null ? sc.pitch : .42 });
          if (!userMoved) { Object.assign(cam, { yaw: home.yaw, pitch: home.pitch, dist: home.dist, tgt: home.tgt.slice() }); goal = null; }
        }
        draw();
      },
      reset() { from = new Map(); last = new Map(); userMoved = false; },
    };
  }
  return { create };
})();

/* colours of the 3D view, the same meaning as in 2D */
const C3 = { bar: '1f6f7d', cmp: 'f4c95d', sw: 'd0453b', done: '43a047', pv: '8e44ad', dim: 'b9bfc3', box: 'eae6dc', on: 'f4c95d', ok: '8bc34a', bad: 'ef7a6f', node: 'eae6dc', seen: '80cbc4', edge: '8d8a82', tree: '1f6f7d', ar: '6d6a62', floor: 'd8d3c4' };
