/* Example 15: KAI hisson se bani keys - jodiyan, grid points, structs.
 *
 * (x, y) ko hash karne ke tareeke:
 *   (a) ek 64-bit integer mein PACK karo:  key = ((uint64_t)(uint32_t)x << 32) | (uint32_t)y
 *       exact, key mein khud koi collision nahi -> phir us integer ko hash karo.
 *   (b) hashes COMBINE karo: h = h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2))   (boost::hash_combine)
 *   BURA: h = x + y      -> (1,2) aur (2,1) aur (0,3) sab takraate hain
 *   BURA: h = x ^ y      -> (x, x) hamesha 0 deta hai
 * Structs ke liye: FIELD DAR FIELD hash karo, raw bytes ko kabhi memcmp/hash mat karo (padding bytes kachra hain).
 *
 * Demo: packed keys ke set se grid par random walk dwara dekhe gaye distinct points gino,
 * aur maapo ki 100x100 grid ke saare points ke liye bure vs achhe hashes kitne buckets use karte hain.
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <assert.h>
#include "../solutions/rnd.h"

static uint64_t pack(int x, int y) { return ((uint64_t)(uint32_t)x << 32) | (uint32_t)y; }
static uint64_t mix64(uint64_t z)                      /* splitmix64 finaliser */
{
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
    return z ^ (z >> 31);
}
static uint32_t combine(uint32_t h1, uint32_t h2) { return h1 ^ (h2 + 0x9e3779b9u + (h1 << 6) + (h1 >> 2)); }
static uint32_t hint(uint32_t x) { x ^= x >> 16; x *= 0x45d9f3bu; x ^= x >> 16; return x; }

/* packed points ka ek set */
typedef struct { uint64_t *key; unsigned char *used; int cap, n; } PSet;
static int padd(PSet *s, uint64_t k)
{
    uint64_t h = mix64(k) & (s->cap - 1);
    while (s->used[h]) { if (s->key[h] == k) return 0; h = (h + 1) & (s->cap - 1); }
    s->used[h] = 1; s->key[h] = k; s->n++;
    return 1;
}

static int buckets_used(uint32_t (*f)(int, int))
{
    enum { M = 4096 };
    static char b[M];
    memset(b, 0, sizeof b);
    int used = 0;
    for (int x = 0; x < 100; x++) for (int y = 0; y < 100; y++) { uint32_t h = f(x, y) % M; if (!b[h]) { b[h] = 1; used++; } }
    return used;
}
static uint32_t f_sum(int x, int y) { return (uint32_t)(x + y); }
static uint32_t f_xor(int x, int y) { return (uint32_t)(x ^ y); }
static uint32_t f_comb(int x, int y) { return combine(hint((uint32_t)x), hint((uint32_t)y)); }
static uint32_t f_pack(int x, int y) { return (uint32_t)mix64(pack(x, y)); }

int main(void)
{
    printf("10000 grid points into 4096 buckets - buckets used:\n");
    printf("  x+y           : %4d\n", buckets_used(f_sum));
    printf("  x^y           : %4d\n", buckets_used(f_xor));
    printf("  hash_combine  : %4d\n", buckets_used(f_comb));
    printf("  pack + mix64  : %4d   (random would use about 3725)\n", buckets_used(f_pack));

    /* random walk: robot kitne distinct cells par jaata hai? */
    PSet s = {.cap = 1 << 16, .n = 0};
    s.key = malloc(s.cap * sizeof(uint64_t)); s.used = calloc(s.cap, 1);
    static char seen[401][401];                     /* reference: direct table, walk -200..200 mein rehta hai */
    memset(seen, 0, sizeof seen);
    int x = 0, y = 0, ref = 0;
    padd(&s, pack(x, y)); seen[200][200] = 1; ref = 1;
    for (int step = 0; step < 20000; step++) {
        int d = rnd(0, 3);
        x += d == 0 ? 1 : d == 1 ? -1 : 0;
        y += d == 2 ? 1 : d == 3 ? -1 : 0;
        if (x < -200 || x > 200 || y < -200 || y > 200) { x = y = 0; }
        padd(&s, pack(x, y));
        if (!seen[x + 200][y + 200]) { seen[x + 200][y + 200] = 1; ref++; }
    }
    printf("robot visited %d distinct cells (reference %d)\n", s.n, ref);
    assert(s.n == ref);
    assert(pack(-1, 2) != pack(2, -1));
    free(s.key); free(s.used);
    return 0;
}
