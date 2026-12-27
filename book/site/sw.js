/* DSA-in-C book: service worker. It keeps the book on the device so it opens fast and works offline.
   Files of this version (asked for with ?v=<version>) come from the cache first; other pages from the network,
   with the saved copy when there is no network. The build writes the version and the list of files. MIT License. */
'use strict';
const V = 'dev', SHELL = [];
const BOOK = 'dsa-' + V, CDN = 'dsa-cdn';
self.addEventListener('install', e => {
  e.waitUntil(caches.open(BOOK).then(c => c.addAll(['./', ...SHELL])).then(() => self.skipWaiting()));
});
self.addEventListener('activate', e => {
  e.waitUntil(caches.keys().then(ks => Promise.all(ks.filter(k => k.startsWith('dsa-') && k !== BOOK && k !== CDN).map(k => caches.delete(k)))).then(() => self.clients.claim()));
});
const put = (name, req, res) => { if (res && (res.ok || res.type === 'opaque')) { const c = res.clone(); caches.open(name).then(x => x.put(req, c)); } return res; };
self.addEventListener('fetch', e => {
  const r = e.request, u = new URL(r.url);
  if (r.method !== 'GET') return;
  if (u.origin !== location.origin) {   /* the diagram library from the CDN */
    if (u.hostname === 'cdn.jsdelivr.net') e.respondWith(caches.match(r).then(m => m || fetch(r).then(x => put(CDN, r, x))));
    return;
  }
  if (r.mode === 'navigate') {   /* the page itself: newest when online */
    e.respondWith(fetch(r).then(x => put(BOOK, './', x)).catch(() => caches.match('./')));
    return;
  }
  if (u.searchParams.get('v') === V) {   /* a file of this version never changes */
    e.respondWith(caches.match(r).then(m => m || fetch(r).then(x => put(BOOK, r, x))));
    return;
  }
  e.respondWith(fetch(r).then(x => put(BOOK, r, x)).catch(() => caches.match(r)));
});
