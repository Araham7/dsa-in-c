// Layout check: open book pages at several screen widths, list anything wider than the screen, take screenshots.
import { chromium, devices } from 'playwright';
import fs from 'fs';
const OUT = process.argv[2] || 'shots', BASE = 'http://localhost:8080/';
fs.mkdirSync(OUT, { recursive: true });
const sizes = [['p360', { width: 360, height: 760, mobile: 1 }], ['p412', { width: 412, height: 915, mobile: 1 }], ['t768', { width: 768, height: 1024, mobile: 1 }], ['l1024', { width: 1024, height: 768 }], ['d1440', { width: 1440, height: 900 }]];
const pages = (process.env.PAGES || 'home=#/hinglish|viz=#/hinglish/viz|chap=#/hinglish/phase-05/9|prob=#/hinglish/phase-06/problems|edit=#/hinglish/editor|about=#/hinglish/about|mm=#/hinglish/phase-00/5|bnchap=#/bn/phase-06/4|bnviz=#/bn/viz|bnmm=#/bn/phase-00/5').split('|').map(s => s.split('='));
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
        const q = e.getBoundingClientRect(); if (!q.width || e.closest('#side,#find,#toast')) continue;
        if (q.right > W + 1 || q.left < -1) { let p = e.parentElement, clipped = false; while (p && p !== document.body) { const o = getComputedStyle(p); if (/(hidden|auto|scroll|clip)/.test(o.overflowX)) { const pq = p.getBoundingClientRect(); if (pq.right <= W + 1 && pq.left >= -1) { clipped = true; break; } } p = p.parentElement; }
          if (!clipped) over.push((e.tagName.toLowerCase() + (e.id ? '#' + e.id : '') + (e.className && typeof e.className === 'string' ? '.' + e.className.trim().split(/\s+/).join('.') : '')) + ` [${Math.round(q.left)}..${Math.round(q.right)}]`); }
      }
      return { W, sw: document.documentElement.scrollWidth, over: over.slice(0, 12), n: over.length };
    });
    report.push({ size: sn, page: pn, ...r, errs: errs.splice(0) });
    await pg.screenshot({ path: `${OUT}/${sn}-${pn}.png`, fullPage: false });
    if (pn === 'mm' || pn === 'bnmm') {
      await pg.waitForTimeout(2500);
      const info = await pg.evaluate(() => { const m = document.querySelector('pre.mermaid'); m.scrollIntoView({ block: 'center' }); const q = m.getBoundingClientRect(), n = document.querySelector('.pnav').getBoundingClientRect(); return { mm: [Math.round(q.width), Math.round(q.height)], done: m.hasAttribute('data-processed'), nav: [Math.round(n.top), Math.round(n.bottom), innerHeight] }; });
      report[report.length - 1].mm = info; console.log('MM', sn, JSON.stringify(info));
      await pg.waitForTimeout(400); await pg.screenshot({ path: `${OUT}/${sn}-mm2.png` });
      if (sn === 'p412' || sn === 'd1440') { await pg.click('pre.mermaid'); await pg.waitForTimeout(600); await pg.screenshot({ path: `${OUT}/${sn}-mmview.png` }); await pg.keyboard.press('Escape'); }
    }
    if (pn === 'viz') { await pg.evaluate(() => document.querySelectorAll('.viz')[1].scrollIntoView()); await pg.waitForTimeout(800); await pg.screenshot({ path: `${OUT}/${sn}-viz2.png` }); }
  }
  await ctx.close();
}
{ /* practice: starter, Submit that fails, Submit with the solution, then the problems page */
  const ctx = await b.newContext({ viewport: { width: 412, height: 915 }, isMobile: true, hasTouch: true, deviceScaleFactor: 2 });
  const pg = await ctx.newPage(); const errs = []; pg.on('pageerror', e => errs.push(String(e)));
  const f = 'phase-03-arrays-strings/solutions/p32_longest_common_prefix.c';
  await pg.goto(BASE + '#/hinglish/editor?f=' + encodeURIComponent(f) + '&p=P32&practice=1', { waitUntil: 'networkidle' }); await pg.waitForTimeout(1200);
  await pg.screenshot({ path: `${OUT}/practice-starter.png` });
  const sub = async () => { await pg.click('.bsub'); await pg.waitForFunction(() => /✓|✗|🎉/.test(document.querySelector('.out').textContent), null, { timeout: 30000 }); await pg.waitForTimeout(300); return pg.evaluate(() => document.querySelector('.out').textContent); };
  const r1 = await sub(); await pg.evaluate(() => document.querySelector('.out').scrollIntoView()); await pg.screenshot({ path: `${OUT}/practice-fail.png` });
  const sol = await (await pg.request.get(BASE + 'src/hinglish/' + f)).text();
  await pg.evaluate(s => { const t = document.querySelector('.ce textarea'); t.value = s; t.dispatchEvent(new Event('input')); }, sol);
  await pg.waitForTimeout(800);
  const r2 = await sub(); await pg.evaluate(() => document.querySelector('.out').scrollIntoView()); await pg.screenshot({ path: `${OUT}/practice-pass.png` });
  await pg.goto(BASE + '#/hinglish/phase-03/problems/P32', { waitUntil: 'networkidle' }); await pg.waitForTimeout(1200); await pg.screenshot({ path: `${OUT}/practice-problems.png` });
  const prog = await pg.evaluate(() => (document.querySelector('.prog') || {}).textContent);
  await pg.goto(BASE + '#/hinglish/phase-01/problems/P02', { waitUntil: 'networkidle' }); await pg.waitForTimeout(1000);
  await pg.evaluate(() => { const d = document.querySelector('#P02 details.sol'); if (d) d.open = true; });
  await pg.click('#P02 .bself'); await pg.waitForTimeout(800);
  const self = await pg.evaluate(() => ({ solved: !!document.querySelector('#P02 .solved'), prog: document.querySelector('.prog').textContent }));
  await pg.evaluate(() => { const d = document.querySelector('#P02 details.sol'); if (d) d.open = true; document.querySelector('#P02').scrollIntoView(); });
  await pg.waitForTimeout(400); await pg.screenshot({ path: `${OUT}/practice-proof.png` });
  console.log('SELF', JSON.stringify(self));
  await pg.goto(BASE + '#/hinglish/gcc', { waitUntil: 'networkidle' }); await pg.waitForTimeout(1500); await pg.screenshot({ path: `${OUT}/gcc-page.png` });
  await pg.goto(BASE + '#/bn/phase-06/4', { waitUntil: 'networkidle' }); await pg.waitForTimeout(800);
  const rep = await pg.evaluate(() => { const a = document.querySelector('.report a'); a.scrollIntoView({ block: 'center' }); return a.href; });
  await pg.screenshot({ path: `${OUT}/report-link.png` });
  console.log('PRACTICE', JSON.stringify({ r1, r2, prog, rep: rep.slice(0, 160), errs }));
  report.push({ size: 'practice', page: 'P32', W: 0, sw: 0, n: 0, over: [], errs, practice: { r1, r2, prog, rep } });
  await ctx.close();
}
{ /* offline: the service worker keeps the book */
  const ctx = await b.newContext({ viewport: { width: 412, height: 915 }, isMobile: true, hasTouch: true, deviceScaleFactor: 2 });
  const pg = await ctx.newPage();
  await pg.goto(BASE + '#/hinglish/phase-06/4', { waitUntil: 'networkidle' });
  const sw = await pg.evaluate(async () => { const r = await navigator.serviceWorker.ready; return !!r.active; });
  await pg.waitForTimeout(6000);   /* let it keep the rest of the book */
  const man = await pg.evaluate(async () => (await (await fetch('manifest.webmanifest')).json()).name);
  await ctx.setOffline(true);
  await pg.goto(BASE + '#/hinglish/phase-09/2', { waitUntil: 'load' }); await pg.waitForTimeout(2500);
  const h1 = await pg.evaluate(() => (document.querySelector('#main h1') || {}).textContent || '');
  const inst = await pg.evaluate(() => ({ hidden: document.querySelector('#bInst').hidden, title: document.querySelector('#bInst').title }));
  report.push({ size: 'offline', page: 'phase-09/2', W: 0, sw: 0, n: 0, over: [], errs: [], offline: { swActive: sw, manifest: man, h1, inst } });
  console.log('OFFLINE', JSON.stringify({ sw, man, h1, inst }));
  await pg.screenshot({ path: `${OUT}/offline-p412.png` });
  await ctx.close();
}
fs.writeFileSync(`${OUT}/report.json`, JSON.stringify(report, null, 1));
for (const r of report) console.log(r.size, r.page, 'W', r.W, 'scrollW', r.sw, 'over', r.n, r.over.slice(0, 4).join(' | '), r.errs.length ? 'ERR ' + r.errs[0] : '');
await b.close();
