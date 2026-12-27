/* Problem 33: CUCKOO HASHING - ek set jahan lookup WORST CASE mein O(1) hai.
 *
 * Do tables T[0], T[1] aur do hash functions. Key k SIRF
 * T[0][h0(k)] ya T[1][h1(k)] par reh sakti hai, isliye contains() theek 2 slots dekhta hai.
 * insert(k): k ko T[0][h0(k)] mein daalo. Agar wahan koi aur key thi, use BAHAR DHAKELO
 * (jaise cuckoo ka bachcha ghonsle se ande bahar dhakelta hai) DOOSRI table mein uske
 * slot mein, jo kisi aur key ko dhakel sakti hai, aur aage.
 * Agar dhakelna bahut lamba chale (ek cycle), NAYE hash functions (naye seeds) chuno
 * aur dobara banao; agar yeh fail hota rahe, size dugna karo.
 * Ise achhe se chalaane ke liye kul load ~45% se neeche rakho.
 * Ek reference bitmap se jaancha gaya.
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

#define NONE INT32_MIN                                   /* khaali slot (yeh key value allowed nahi) */
#define MAX_KICKS 64
typedef struct { int *t[2]; int cap, n, rebuilds; uint64_t seed[2]; } Cuckoo;

static uint32_t hsh(uint64_t seed, int k, int cap)
{
    uint64_t z = (uint64_t)(uint32_t)k ^ seed;
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
    z ^= z >> 31;
    return (uint32_t)(z % (uint64_t)cap);
}

static void alloc_tables(Cuckoo *c, int cap)
{
    c->cap = cap; c->n = 0;
    for (int w = 0; w < 2; w++) { c->t[w] = malloc(cap * sizeof(int)); for (int i = 0; i < cap; i++) c->t[w][i] = NONE; }
    c->seed[0] = ((uint64_t)rnd(0, 1 << 30) << 32) ^ (uint64_t)rnd(0, 1 << 30);   /* naye hash functions */
    c->seed[1] = ((uint64_t)rnd(0, 1 << 30) << 32) ^ (uint64_t)rnd(0, 1 << 30);
}

int ck_contains(const Cuckoo *c, int k)
{
    return c->t[0][hsh(c->seed[0], k, c->cap)] == k || c->t[1][hsh(c->seed[1], k, c->cap)] == k;
}

/* dhakelne wala loop. Safal hone par NONE return karta hai, ya fail hone par beghar bachi key. */
static int kick_in(Cuckoo *c, int k)
{
    int w = 0;
    for (int step = 0; step < MAX_KICKS; step++) {
        uint32_t i = hsh(c->seed[w], k, c->cap);
        int out = c->t[w][i];
        c->t[w][i] = k;
        if (out == NONE) { c->n++; return NONE; }
        k = out;                                         /* nikali gayi key apni DOOSRI table try karti hai */
        w ^= 1;
    }
    return k;
}

/* naye seeds aur capacity >= cap ke saath dobara banao, saari maujooda keys plus 'extra' (agar NONE nahi) samet */
static void rebuild(Cuckoo *c, int cap, int extra)
{
    int nk = 0, *keys = malloc((2 * c->cap + 1) * sizeof(int));
    for (int w = 0; w < 2; w++) for (int i = 0; i < c->cap; i++) if (c->t[w][i] != NONE) keys[nk++] = c->t[w][i];
    if (extra != NONE) keys[nk++] = extra;
    for (int attempt = 1; ; attempt++) {
        free(c->t[0]); free(c->t[1]);
        alloc_tables(c, cap);
        c->rebuilds++;
        int ok = 1;
        for (int i = 0; i < nk && ok; i++) ok = kick_in(c, keys[i]) == NONE;
        if (ok) break;
        if (attempt % 4 == 0) cap *= 2;                  /* naye seeds fail hote rahe: ise zyada jagah do */
    }
    free(keys);
}

void ck_insert(Cuckoo *c, int k)
{
    if (ck_contains(c, k)) return;
    if ((c->n + 1) * 100 > 2 * c->cap * 45) rebuild(c, c->cap * 2, NONE);   /* load < 45% rakho */
    int homeless = kick_in(c, k);
    if (homeless != NONE) rebuild(c, c->cap, homeless);                     /* ek cycle: naye hash functions */
}

void ck_remove(Cuckoo *c, int k)
{
    for (int w = 0; w < 2; w++) {
        uint32_t i = hsh(c->seed[w], k, c->cap);
        if (c->t[w][i] == k) { c->t[w][i] = NONE; c->n--; return; }
    }
}

int main(void)
{
    Cuckoo c = {.rebuilds = 0};
    alloc_tables(&c, 8);
    static unsigned char ref[50001];
    memset(ref, 0, sizeof ref);
    for (int t = 0; t < 200000; t++) {
        int k = rnd(0, 50000), op = rnd(0, 3);
        if (op <= 1) { ck_insert(&c, k); ref[k] = 1; }
        else if (op == 2) { ck_remove(&c, k); ref[k] = 0; }
        else assert(ck_contains(&c, k) == ref[k]);
    }
    int cnt = 0;
    for (int i = 0; i <= 50000; i++) { cnt += ref[i]; assert(ck_contains(&c, i) == ref[i]); }
    assert(cnt == c.n);
    printf("p33 OK (n=%d, 2 tables of %d, load %.2f, rebuilds %d)\n", c.n, c.cap, (double)c.n / (2 * c.cap), c.rebuilds);
    free(c.t[0]); free(c.t[1]);
    return 0;
}
