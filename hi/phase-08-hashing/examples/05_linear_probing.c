/* उदाहरण 05: LINEAR PROBING और TOMBSTONES के साथ OPEN ADDRESSING।
 *
 * सभी entries एक ऐरे के अंदर रहती हैं। Collision पर, अगला slot आज़माएँ:
 *     i, i+1, i+2, ...  (wrap करते हुए)
 * असल ज़िंदगी: नंबर वाले spots की लाइन में parking - अगर "आपका" spot भरा है,
 * आप अगला ख़ाली लेते हैं, और कार खोजते समय अपने spot से आगे चलते हैं
 * जब तक वह मिल न जाए या कोई EMPTY spot न आ जाए।
 *
 * Delete करना मुश्किल है: अगर हम बस slot ख़ाली कर दें, बाद का search वहाँ
 * बहुत जल्दी रुक सकता है और आगे की key चूक सकता है। इसलिए delete किए slots
 * TOMBSTONES बनते हैं: searches उनके पार चलते हैं, inserts उन्हें दोबारा इस्तेमाल कर सकते हैं।
 *
 * हम (used + tombstones) <= 0.5 * capacity रखते हैं; वरना दोबारा बनाते हैं:
 *   - दोगुने आकार पर अगर जीवित keys सच में table भरती हैं (used > cap/4),
 *   - उसी आकार पर अगर ज़्यादातर tombstones थे (बस सफ़ाई)।
 * दोबारा बनाने में सिर्फ़ FULL slots दोबारा insert होते हैं, इसलिए सभी tombstones ग़ायब हो जाते हैं।
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include "../solutions/rnd.h"

enum { EMPTY = 0, FULL = 1, TOMB = 2 };
typedef struct { int *key, *val; unsigned char *st; int cap, used, tombs; } LP;

static uint32_t mix(uint32_t x) { x ^= x >> 16; x *= 0x45d9f3bu; x ^= x >> 16; return x; }

LP *lp_new(int cap)                                  /* cap 2 की घात होनी चाहिए */
{
    LP *t = malloc(sizeof *t);
    t->cap = cap; t->used = t->tombs = 0;
    t->key = malloc(cap * sizeof(int)); t->val = malloc(cap * sizeof(int));
    t->st = calloc(cap, 1);                          /* सब EMPTY */
    return t;
}
void lp_free(LP *t) { free(t->key); free(t->val); free(t->st); free(t); }

/* 'key' वाला slot लौटाता है, या -1 */
static int find(const LP *t, int key)
{
    for (uint32_t i = mix((uint32_t)key) & (t->cap - 1); ; i = (i + 1) & (t->cap - 1)) {
        if (t->st[i] == EMPTY) return -1;            /* सच में ख़ाली slot search ख़त्म करता है */
        if (t->st[i] == FULL && t->key[i] == key) return (int)i;
    }                                               /* कभी अनंत नहीं: table कभी FULL/TOMB से भरा नहीं होता */
}

void lp_put(LP *t, int key, int val);
static void grow(LP *t)
{
    LP *n = lp_new(t->used * 4 > t->cap ? t->cap * 2 : t->cap);   /* बढ़ाएँ, या बस tombstones साफ़ करें */
    for (int i = 0; i < t->cap; i++) if (t->st[i] == FULL) lp_put(n, t->key[i], t->val[i]);
    free(t->key); free(t->val); free(t->st);
    *t = *n; free(n);                                /* n के ऐरे ले लें */
}

void lp_put(LP *t, int key, int val)
{
    int f = find(t, key);
    if (f >= 0) { t->val[f] = val; return; }
    if ((t->used + t->tombs + 1) * 2 > t->cap) grow(t);
    uint32_t i = mix((uint32_t)key) & (t->cap - 1);
    while (t->st[i] == FULL) i = (i + 1) & (t->cap - 1);   /* पहला EMPTY या TOMB */
    if (t->st[i] == TOMB) t->tombs--;
    t->st[i] = FULL; t->key[i] = key; t->val[i] = val; t->used++;
}

int lp_get(const LP *t, int key, int *val) { int f = find(t, key); if (f < 0) return 0; *val = t->val[f]; return 1; }

int lp_del(LP *t, int key)
{
    int f = find(t, key);
    if (f < 0) return 0;
    t->st[f] = TOMB; t->used--; t->tombs++;          /* EMPTY नहीं - probe chain को साबुत रखें */
    return 1;
}

int main(void)
{
    LP *t = lp_new(8);
    /* ज़बरदस्ती cluster बनाएँ: दिखाएँ tombstones क्यों ज़रूरी हैं */
    for (int k = 0; k < 3; k++) lp_put(t, k * 8, k);  /* keys टकरा सकती हैं और run बना सकती हैं */
    int v;
    for (int k = 0; k < 3; k++) assert(lp_get(t, k * 8, &v) && v == k);
    lp_del(t, 0);                                     /* run की पहली key delete करें */
    assert(lp_get(t, 8, &v) && lp_get(t, 16, &v));     /* tombstone की वजह से अब भी मिल गया */
    lp_free(t);

    t = lp_new(4);
    int present[300] = {0}, value[300];
    for (int s = 0; s < 200000; s++) {
        int k = rnd(0, 299), op = rnd(0, 2);
        if (op == 0) { int x = rnd(0, 99999); lp_put(t, k, x); present[k] = 1; value[k] = x; }
        else if (op == 1) { assert(lp_del(t, k) == present[k]); present[k] = 0; }
        else { int g = lp_get(t, k, &v); assert(g == present[k]); if (g) assert(v == value[k]); }
    }
    printf("linear probing OK: cap=%d used=%d tombstones=%d\n", t->cap, t->used, t->tombs);
    lp_free(t);
    return 0;
}
