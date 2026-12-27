/* Example 05: LINEAR PROBING aur TOMBSTONES ke saath OPEN ADDRESSING.
 *
 * Saari entries ek array ke andar rehti hain. Collision par, agla slot try karo:
 *     i, i+1, i+2, ...  (wrap karte hue)
 * Asli zindagi: numbered spots ki line mein parking - agar "tumhara" spot bhara hai,
 * tum agla khaali lete ho, aur car dhoondhte waqt apne spot se aage chalte ho
 * jab tak woh mil na jaaye ya koi EMPTY spot na aa jaaye.
 *
 * Delete karna mushkil hai: agar hum bas slot khaali kar dein, baad ka search wahan
 * bahut jaldi ruk sakta hai aur aage ki key chook sakta hai. Isliye delete kiye slots
 * TOMBSTONES bante hain: searches unke paar chalte hain, inserts unhe dobara use kar sakte hain.
 *
 * Hum (used + tombstones) <= 0.5 * capacity rakhte hain; warna DOBARA BANAATE hain:
 *   - dugne size par agar zinda keys sach mein table bharti hain (used > cap/4),
 *   - USI size par agar zyadatar tombstones the (bas safaai).
 * Dobara banaane mein sirf FULL slots dobara insert hote hain, isliye saare tombstones gayab ho jaate hain.
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include "../solutions/rnd.h"

enum { EMPTY = 0, FULL = 1, TOMB = 2 };
typedef struct { int *key, *val; unsigned char *st; int cap, used, tombs; } LP;

static uint32_t mix(uint32_t x) { x ^= x >> 16; x *= 0x45d9f3bu; x ^= x >> 16; return x; }

LP *lp_new(int cap)                                  /* cap 2 ki power honi chahiye */
{
    LP *t = malloc(sizeof *t);
    t->cap = cap; t->used = t->tombs = 0;
    t->key = malloc(cap * sizeof(int)); t->val = malloc(cap * sizeof(int));
    t->st = calloc(cap, 1);                          /* sab EMPTY */
    return t;
}
void lp_free(LP *t) { free(t->key); free(t->val); free(t->st); free(t); }

/* 'key' wala slot return karta hai, ya -1 */
static int find(const LP *t, int key)
{
    for (uint32_t i = mix((uint32_t)key) & (t->cap - 1); ; i = (i + 1) & (t->cap - 1)) {
        if (t->st[i] == EMPTY) return -1;            /* sach mein khaali slot search khatam karta hai */
        if (t->st[i] == FULL && t->key[i] == key) return (int)i;
    }                                               /* kabhi anant nahi: table kabhi FULL/TOMB se bhara nahi hota */
}

void lp_put(LP *t, int key, int val);
static void grow(LP *t)
{
    LP *n = lp_new(t->used * 4 > t->cap ? t->cap * 2 : t->cap);   /* badhao, ya bas tombstones saaf karo */
    for (int i = 0; i < t->cap; i++) if (t->st[i] == FULL) lp_put(n, t->key[i], t->val[i]);
    free(t->key); free(t->val); free(t->st);
    *t = *n; free(n);                                /* n ke arrays le lo */
}

void lp_put(LP *t, int key, int val)
{
    int f = find(t, key);
    if (f >= 0) { t->val[f] = val; return; }
    if ((t->used + t->tombs + 1) * 2 > t->cap) grow(t);
    uint32_t i = mix((uint32_t)key) & (t->cap - 1);
    while (t->st[i] == FULL) i = (i + 1) & (t->cap - 1);   /* pehla EMPTY ya TOMB */
    if (t->st[i] == TOMB) t->tombs--;
    t->st[i] = FULL; t->key[i] = key; t->val[i] = val; t->used++;
}

int lp_get(const LP *t, int key, int *val) { int f = find(t, key); if (f < 0) return 0; *val = t->val[f]; return 1; }

int lp_del(LP *t, int key)
{
    int f = find(t, key);
    if (f < 0) return 0;
    t->st[f] = TOMB; t->used--; t->tombs++;          /* EMPTY NAHI - probe chain ko saabut rakho */
    return 1;
}

int main(void)
{
    LP *t = lp_new(8);
    /* zabardasti cluster banao: dikhao tombstones kyun zaroori hain */
    for (int k = 0; k < 3; k++) lp_put(t, k * 8, k);  /* keys takra sakti hain aur run bana sakti hain */
    int v;
    for (int k = 0; k < 3; k++) assert(lp_get(t, k * 8, &v) && v == k);
    lp_del(t, 0);                                     /* run ki pehli key delete karo */
    assert(lp_get(t, 8, &v) && lp_get(t, 16, &v));     /* tombstone ki wajah se ab bhi mil gaya */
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
