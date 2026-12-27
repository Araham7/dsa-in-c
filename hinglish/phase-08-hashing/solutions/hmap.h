/* hmap.h - ek chhota dobara use hone wala hash map: long long key -> long long value.
 *
 * Open addressing, linear probing, tombstones, power-of-two capacity,
 * splitmix64 mixer, jab (used + tombs) > cap/2 to badhta hai.
 * Sab kuch static inline hai taaki har solution ise bina warnings ke include kar sake.
 *
 *   HMap *m = hm_new(expected_n);
 *   hm_put(m, k, v);           set k -> v
 *   long long *p = hm_ref(m, k, def);  value ka pointer (naya ho to def insert karke)
 *   hm_get(m, k, &v)           mila to 1
 *   hm_has(m, k)               maujood ho to 1
 *   hm_del(m, k)               maujood tha to 1
 *   iterate: for (int i = 0; i < m->cap; i++) if (m->st[i] == HM_FULL) use m->key[i], m->val[i]
 *   hm_free(m);
 * NOTE: hm_ref ka pointer sirf agle insert tak valid hai (jo table badha sakta hai).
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

static inline HMap *hm_new_cap(int cap)                     /* cap power of two hona chahiye */
{
    HMap *m = malloc(sizeof *m);
    m->cap = cap; m->used = m->tombs = 0;
    m->key = malloc(cap * sizeof(long long));
    m->val = malloc(cap * sizeof(long long));
    m->st = calloc(cap, 1);
    return m;
}

static inline HMap *hm_new(int expected)                    /* bina badhe 'expected' keys ki jagah */
{
    int cap = 16;
    while (cap < 2 * expected + 2) cap *= 2;
    return hm_new_cap(cap);
}

static inline void hm_free(HMap *m) { free(m->key); free(m->val); free(m->st); free(m); }

static inline int hm_find(const HMap *m, long long k)          /* slot index ya -1 */
{
    for (uint64_t i = hm_mix((uint64_t)k) & (m->cap - 1); ; i = (i + 1) & (m->cap - 1)) {
        if (m->st[i] == HM_EMPTY) return -1;
        if (m->st[i] == HM_FULL && m->key[i] == k) return (int)i;
    }
}

static inline void hm_put(HMap *m, long long k, long long v);
static inline void hm_rebuild(HMap *m)
{
    /* zinda keys table ka > 1/4 bharein to dugna, warna same size (bas tombstones saaf) */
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
