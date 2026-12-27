/* উদাহরণ 05: LINEAR PROBING আর TOMBSTONE-সহ OPEN ADDRESSING।
 *
 * সব entry একটি অ্যারের ভেতরে থাকে। Collision-এ পরের slot চেষ্টা করো:
 *     i, i+1, i+2, ...  (ঘুরে এসে)
 * বাস্তব জীবন: নম্বরযুক্ত spot-এর সারিতে parking - "তোমার" spot ভরা থাকলে
 * তুমি পরের ফাঁকাটা নাও, আর গাড়ি খুঁজতে নিজের spot থেকে সামনে হাঁটো
 * যতক্ষণ না পাও বা কোনো EMPTY spot আসে।
 *
 * Delete কঠিন: শুধু slot খালি করলে পরের search সেখানে
 * খুব আগে থেমে আরও সামনের key হারাতে পারে। তাই delete করা slot
 * TOMBSTONE হয়: search তাদের পেরিয়ে চলে, insert তাদের আবার ব্যবহার করতে পারে।
 *
 * আমরা (used + tombstones) <= 0.5 * capacity রাখি; নইলে আবার বানাই:
 *   - দ্বিগুণ আকারে যদি জীবিত key সত্যিই table ভরায় (used > cap/4),
 *   - একই আকারে যদি বেশিরভাগ tombstone ছিল (শুধু পরিষ্কার)।
 * আবার বানাতে শুধু FULL slot আবার insert হয়, তাই সব tombstone মুছে যায়।
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>
#include "../solutions/rnd.h"

enum { EMPTY = 0, FULL = 1, TOMB = 2 };
typedef struct { int *key, *val; unsigned char *st; int cap, used, tombs; } LP;

static uint32_t mix(uint32_t x) { x ^= x >> 16; x *= 0x45d9f3bu; x ^= x >> 16; return x; }

LP *lp_new(int cap)                                  /* cap 2-এর ঘাত হতে হবে */
{
    LP *t = malloc(sizeof *t);
    t->cap = cap; t->used = t->tombs = 0;
    t->key = malloc(cap * sizeof(int)); t->val = malloc(cap * sizeof(int));
    t->st = calloc(cap, 1);                          /* সব EMPTY */
    return t;
}
void lp_free(LP *t) { free(t->key); free(t->val); free(t->st); free(t); }

/* 'key' থাকা slot ফেরত দেয়, বা -1 */
static int find(const LP *t, int key)
{
    for (uint32_t i = mix((uint32_t)key) & (t->cap - 1); ; i = (i + 1) & (t->cap - 1)) {
        if (t->st[i] == EMPTY) return -1;            /* সত্যিকারের ফাঁকা slot search শেষ করে */
        if (t->st[i] == FULL && t->key[i] == key) return (int)i;
    }                                               /* কখনো অসীম নয়: table কখনো FULL/TOMB-এ ভরা থাকে না */
}

void lp_put(LP *t, int key, int val);
static void grow(LP *t)
{
    LP *n = lp_new(t->used * 4 > t->cap ? t->cap * 2 : t->cap);   /* বাড়াও, বা শুধু tombstone পরিষ্কার করো */
    for (int i = 0; i < t->cap; i++) if (t->st[i] == FULL) lp_put(n, t->key[i], t->val[i]);
    free(t->key); free(t->val); free(t->st);
    *t = *n; free(n);                                /* n-এর অ্যারে নিয়ে নাও */
}

void lp_put(LP *t, int key, int val)
{
    int f = find(t, key);
    if (f >= 0) { t->val[f] = val; return; }
    if ((t->used + t->tombs + 1) * 2 > t->cap) grow(t);
    uint32_t i = mix((uint32_t)key) & (t->cap - 1);
    while (t->st[i] == FULL) i = (i + 1) & (t->cap - 1);   /* প্রথম EMPTY বা TOMB */
    if (t->st[i] == TOMB) t->tombs--;
    t->st[i] = FULL; t->key[i] = key; t->val[i] = val; t->used++;
}

int lp_get(const LP *t, int key, int *val) { int f = find(t, key); if (f < 0) return 0; *val = t->val[f]; return 1; }

int lp_del(LP *t, int key)
{
    int f = find(t, key);
    if (f < 0) return 0;
    t->st[f] = TOMB; t->used--; t->tombs++;          /* EMPTY নয় - probe chain অটুট রাখো */
    return 1;
}

int main(void)
{
    LP *t = lp_new(8);
    /* জোর করে cluster বানাও: দেখাও tombstone কেন জরুরি */
    for (int k = 0; k < 3; k++) lp_put(t, k * 8, k);  /* key সংঘর্ষ করে run বানাতে পারে */
    int v;
    for (int k = 0; k < 3; k++) assert(lp_get(t, k * 8, &v) && v == k);
    lp_del(t, 0);                                     /* run-এর প্রথম key delete করো */
    assert(lp_get(t, 8, &v) && lp_get(t, 16, &v));     /* tombstone-এর জন্য এখনো পাওয়া গেল */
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
