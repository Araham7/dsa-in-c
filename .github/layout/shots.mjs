// Layout check: open book pages at several screen widths, list anything wider than the screen, take screenshots.
import { chromium, devices } from 'playwright';
import fs from 'fs';
const OUT = process.argv[2] || 'shots', BASE = 'http://localhost:8080/';
fs.mkdirSync(OUT, { recursive: true });
const sizes = [['p360', { width: 360, height: 760, mobile: 1 }], ['p412', { width: 412, height: 915, mobile: 1 }], ['t768', { width: 768, height: 1024, mobile: 1 }], ['l1024', { width: 1024, height: 768 }], ['d1440', { width: 1440, height: 900 }]];
const pages = (process.env.PAGES || 'home=#/hinglish|viz=#/hinglish/viz|chap=#/hinglish/phase-05/9|prob=#/hinglish/phase-06/problems|edit=#/hinglish/editor|about=#/hinglish/about').split('|').map(s => s.split('='));
const b = await chromium.launch({ args: ['--use-gl=angle', '--use-angle=swiftshader', '--enable-unsafe-swiftshader'] });
const report = [];
for (const [sn, s] of sizes) {
  const ctx = await b.newContext({ viewport: { width: s.width, height: s.height }, deviceScaleFactor: s.mobile ? 2 : 1, isMobile: !!s.mobile, hasTouch: !!s.mobile });
  await ctx.addInitScript(() => { try { localStorage.setItem('dsa-vizmode', '3d'); } catch (e) { } });
  const pg = await ctx.newPage(); const errs = []; pg.on('pageerror', e => errs.push(String(e))); pg.on('console', m => { if (m.type() === 'error') errs.push(m.text()); });
  for (const [pn, h] of pages) {
    await pg.goto(BASE + h, { waitUntil: 'networkidle' }); await pg.waitForTimeout(1800);
    const r = await pg.evaluate(() => {
      const W = document.documentElement.clientWidth, over = [];
      for (const e of document.querySelectorAll('body *')) {
        const q = e.getBoundingClientRect(); if (!q.width || getComputedStyle(e).position === 'fixed' && e.id === 'side') continue;
        if (q.right > W + 1 || q.left < -1) { let p = e.parentElement, clipped = false; while (p && p !== document.body) { const o = getComputedStyle(p); if (/(hidden|auto|scroll|clip)/.test(o.overflowX)) { const pq = p.getBoundingClientRect(); if (pq.right <= W + 1 && pq.left >= -1) { clipped = true; break; } } p = p.parentElement; }
          if (!clipped) over.push((e.tagName.toLowerCase() + (e.id ? '#' + e.id : '') + (e.className && typeof e.className === 'string' ? '.' + e.className.trim().split(/\s+/).join('.') : '')) + ` [${Math.round(q.left)}..${Math.round(q.right)}]`); }
      }
      return { W, sw: document.documentElement.scrollWidth, over: over.slice(0, 12), n: over.length };
    });
    report.push({ size: sn, page: pn, ...r, errs: errs.splice(0) });
    await pg.screenshot({ path: `${OUT}/${sn}-${pn}.png`, fullPage: false });
    if (pn === 'viz') { await pg.evaluate(() => document.querySelectorAll('.viz')[1].scrollIntoView()); await pg.waitForTimeout(800); await pg.screenshot({ path: `${OUT}/${sn}-viz2.png` }); }
  }
  await ctx.close();
}
fs.writeFileSync(`${OUT}/report.json`, JSON.stringify(report, null, 1));
for (const r of report) console.log(r.size, r.page, 'W', r.W, 'scrollW', r.sw, 'over', r.n, r.over.slice(0, 4).join(' | '), r.errs.length ? 'ERR ' + r.errs[0] : '');
await b.close();
