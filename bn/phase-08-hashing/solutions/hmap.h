/* hmap.h - একটি ছোট পুনর্ব্যবহারযোগ্য hash map: long long key -> long long value।
 *
 * Open addressing, linear probing, tombstone, power-of-two ক্ষমতা,
 * splitmix64 mixer, (used + tombs) > cap/2 হলে বাড়ে।
 * সবকিছু static inline যাতে প্রতিটি সমাধান warning ছাড়া include করতে পারে।
 *
 *   HMap *m = hm_new(expected_n);
 *   hm_put(m, k, v);           set k -> v
 *   long long *p = hm_ref(m, k, def);  value-এর pointer (নতুন হলে def insert করে)
 *   hm_get(m, k, &v)           পেলে 1
 *   hm_has(m, k)               থাকলে 1
 *   hm_del(m, k)               ছিল তো 1
 *   iterate: for (int i = 0; i < m->cap; i++) if (m->st[i] == HM_FULL) use m->key[i], m->val[i]
 *   hm_free(m);
 * NOTE: hm_ref-এর pointer শুধু পরের insert পর্যন্ত বৈধ (যা table বাড়াতে পারে)।
 */
#ifndef HMAP_H
#define HMAP_H
#include <stdlib.h>
#include <stdint.h>

enum { HM_EMPTY = 0, HM_FULL = 1, HM_TOMB = 2 };
typedef struct { long long *key, *val; unsigned char *st; int cap, used, tombs; } HMap;

static inline uint64_t hm_mix(uint64_t z)
{
    z += 0x9e3779b97f4a7c15ULL;
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
    return z ^ (z >> 31);
}

static inline HMap *hm_new_cap(int cap)                     /* cap power of two হতে হবে */
{
    HMap *m = malloc(sizeof *m);
    m->cap = cap; m->used = m->tombs = 0;
    m->key = malloc(cap * sizeof(long long));
    m->val = malloc(cap * sizeof(long long));
    m->st = calloc(cap, 1);
    return m;
}

static inline HMap *hm_new(int expected)                    /* না বাড়িয়ে 'expected'-টি key-এর জায়গা */
{
    int cap = 16;
    while (cap < 2 * expected + 2) cap *= 2;
    return hm_new_cap(cap);
}

static inline void hm_free(HMap *m) { free(m->key); free(m->val); free(m->st); free(m); }

static inline int hm_find(const HMap *m, long long k)          /* slot index বা -1 */
{
    for (uint64_t i = hm_mix((uint64_t)k) & (m->cap - 1); ; i = (i + 1) & (m->cap - 1)) {
        if (m->st[i] == HM_EMPTY) return -1;
        if (m->st[i] == HM_FULL && m->key[i] == k) return (int)i;
    }
}

static inline void hm_put(HMap *m, long long k, long long v);
static inline void hm_rebuild(HMap *m)
{
    /* জীবিত key table-এর > 1/4 ভরালে দ্বিগুণ, নইলে একই আকার (শুধু tombstone পরিষ্কার) */
    HMap *n = hm_new_cap(m->used * 4 > m->cap ? m->cap * 2 : m->cap);
    for (int i = 0; i < m->cap; i++) if (m->st[i] == HM_FULL) hm_put(n, m->key[i], m->val[i]);
    free(m->key); free(m->val); free(m->st);
    *m = *n;
    free(n);
}

static inline long long *hm_ref(HMap *m, long long k, long long def)
{
    int f = hm_find(m, k);
    if (f >= 0) return &m->val[f];
    if ((m->used + m->tombs + 1) * 2 > m->cap) hm_rebuild(m);
    uint64_t i = hm_mix((uint64_t)k) & (m->cap - 1);
    while (m->st[i] == HM_FULL) i = (i + 1) & (m->cap - 1);
    if (m->st[i] == HM_TOMB) m->tombs--;
    m->st[i] = HM_FULL; m->key[i] = k; m->val[i] = def; m->used++;
    return &m->val[i];
}

static inline void hm_put(HMap *m, long long k, long long v) { *hm_ref(m, k, v) = v; }
static inline int hm_has(const HMap *m, long long k) { return hm_find(m, k) >= 0; }
static inline int hm_get(const HMap *m, long long k, long long *v) { int f = hm_find(m, k); if (f < 0) return 0; *v = m->val[f]; return 1; }
static inline long long hm_get_or(const HMap *m, long long k, long long def) { int f = hm_find(m, k); return f < 0 ? def : m->val[f]; }
static inline int hm_del(HMap *m, long long k)
{
    int f = hm_find(m, k);
    if (f < 0) return 0;
    m->st[f] = HM_TOMB; m->used--; m->tombs++;
    return 1;
}
#endif
