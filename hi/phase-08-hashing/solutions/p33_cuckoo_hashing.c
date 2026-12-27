/* प्रश्न 33: CUCKOO HASHING - एक set जहाँ lookup WORST CASE में O(1) है।
 *
 * दो tables T[0], T[1] और दो hash functions। Key k सिर्फ़
 * T[0][h0(k)] या T[1][h1(k)] पर रह सकती है, इसलिए contains() ठीक 2 slots देखता है।
 * insert(k): k को T[0][h0(k)] में डालें। अगर वहाँ कोई और key थी, उसे बाहर धकेलें
 * (जैसे cuckoo का बच्चा घोंसले से अंडे बाहर धकेलता है) दूसरी table में उसके
 * slot में, जो किसी और key को धकेल सकती है, और आगे।
 * अगर धकेलना बहुत लंबा चले (एक cycle), नए hash functions (नए seeds) चुनें
 * और दोबारा बनाएँ; अगर यह fail होता रहे, आकार दोगुना करें।
 * इसे अच्छे से चलाने के लिए कुल load ~45% से नीचे रखें।
 * एक reference bitmap से जाँचा गया।
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

#define NONE INT32_MIN                                   /* ख़ाली slot (यह key मान अनुमत नहीं) */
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
    c->seed[0] = ((uint64_t)rnd(0, 1 << 30) << 32) ^ (uint64_t)rnd(0, 1 << 30);   /* नए hash functions */
    c->seed[1] = ((uint64_t)rnd(0, 1 << 30) << 32) ^ (uint64_t)rnd(0, 1 << 30);
}

int ck_contains(const Cuckoo *c, int k)
{
    return c->t[0][hsh(c->seed[0], k, c->cap)] == k || c->t[1][hsh(c->seed[1], k, c->cap)] == k;
}

/* धकेलने वाला loop। सफल होने पर NONE लौटाता है, या fail होने पर बेघर बची key। */
static int kick_in(Cuckoo *c, int k)
{
    int w = 0;
    for (int step = 0; step < MAX_KICKS; step++) {
        uint32_t i = hsh(c->seed[w], k, c->cap);
        int out = c->t[w][i];
        c->t[w][i] = k;
        if (out == NONE) { c->n++; return NONE; }
        k = out;                                         /* निकाली गई key अपनी दूसरी table आज़माती है */
        w ^= 1;
    }
    return k;
}

/* नए seeds और क्षमता >= cap के साथ दोबारा बनाएँ, सभी मौजूदा keys और 'extra' (अगर NONE नहीं) समेत */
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
        if (attempt % 4 == 0) cap *= 2;                  /* नए seeds fail होते रहे: इसे ज़्यादा जगह दें */
    }
    free(keys);
}

void ck_insert(Cuckoo *c, int k)
{
    if (ck_contains(c, k)) return;
    if ((c->n + 1) * 100 > 2 * c->cap * 45) rebuild(c, c->cap * 2, NONE);   /* load < 45% रखें */
    int homeless = kick_in(c, k);
    if (homeless != NONE) rebuild(c, c->cap, homeless);                     /* एक cycle: नए hash functions */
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
