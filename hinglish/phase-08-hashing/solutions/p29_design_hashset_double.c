/* Problem 29: Tombstones aur
 *             apne aap badhne ke saath DOUBLE HASHING use karke ints ka HashSet design karo.
 *   probe j:  (h1 + j * h2) & (cap - 1)    cap power of two aur h2 ODD ke saath,
 *   isliye gcd(h2, cap) = 1 aur probe sequence har slot par jaata hai.
 * Key range par ek reference bitmap se jaancha gaya.
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

enum { E = 0, F = 1, T = 2 };
typedef struct { int *key; unsigned char *st; int cap, used, tombs; } DSet;

static uint64_t mix(uint64_t z) { z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL; z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL; return z ^ (z >> 31); }

static DSet *ds_new(int cap) { DSet *s = malloc(sizeof *s); s->cap = cap; s->used = s->tombs = 0; s->key = malloc(cap * sizeof(int)); s->st = calloc(cap, 1); return s; }
static void ds_free(DSet *s) { free(s->key); free(s->st); free(s); }

static int ds_find(const DSet *s, int k)
{
    uint64_t h = mix((uint64_t)(uint32_t)k);
    uint32_t i = (uint32_t)h & (s->cap - 1), step = (uint32_t)(h >> 32) | 1;   /* odd step */
    for (;;) {
        if (s->st[i] == E) return -1;
        if (s->st[i] == F && s->key[i] == k) return (int)i;
        i = (i + step) & (s->cap - 1);
    }
}

static void ds_add(DSet *s, int k);
static void ds_rebuild(DSet *s)
{
    DSet *n = ds_new(s->used * 4 > s->cap ? s->cap * 2 : s->cap);
    for (int i = 0; i < s->cap; i++) if (s->st[i] == F) ds_add(n, s->key[i]);
    free(s->key); free(s->st);
    *s = *n; free(n);
}

static void ds_add(DSet *s, int k)
{
    if (ds_find(s, k) >= 0) return;
    if ((s->used + s->tombs + 1) * 2 > s->cap) ds_rebuild(s);
    uint64_t h = mix((uint64_t)(uint32_t)k);
    uint32_t i = (uint32_t)h & (s->cap - 1), step = (uint32_t)(h >> 32) | 1;
    while (s->st[i] == F) i = (i + step) & (s->cap - 1);
    if (s->st[i] == T) s->tombs--;
    s->st[i] = F; s->key[i] = k; s->used++;
}
static int ds_contains(const DSet *s, int k) { return ds_find(s, k) >= 0; }
static void ds_remove(DSet *s, int k) { int f = ds_find(s, k); if (f >= 0) { s->st[f] = T; s->used--; s->tombs++; } }

int main(void)
{
    DSet *s = ds_new(4);
    ds_add(s, 1); ds_add(s, 2);
    assert(ds_contains(s, 1) && !ds_contains(s, 3));
    ds_add(s, 2); assert(ds_contains(s, 2));
    ds_remove(s, 2); assert(!ds_contains(s, 2));
    ds_free(s);

    s = ds_new(4);
    static unsigned char ref[20001];
    memset(ref, 0, sizeof ref);
    for (int t = 0; t < 300000; t++) {
        int k = rnd(-10000, 10000), op = rnd(0, 2);
        if (op == 0) { ds_add(s, k); ref[k + 10000] = 1; }
        else if (op == 1) { ds_remove(s, k); ref[k + 10000] = 0; }
        else assert(ds_contains(s, k) == ref[k + 10000]);
    }
    int cnt = 0;
    for (int i = 0; i <= 20000; i++) cnt += ref[i];
    assert(cnt == s->used);
    printf("p29 OK (cap=%d used=%d)\n", s->cap, s->used);
    ds_free(s);
    return 0;
}
