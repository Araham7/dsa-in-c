/* সমস্যা 30: অ্যারেতে দুটি সংখ্যার সর্বোচ্চ XOR (অ-ঋণাত্মক, < 2^31)।
 *   [3, 10, 5, 25, 2, 8] -> 28  (5 XOR 25)
 * BINARY TRIE: প্রতিটি সংখ্যা bit 30 থেকে 0 পর্যন্ত bit ধরে insert করো।
 * Query x-এর জন্য প্রতিটি level-এ বিপরীত bit পছন্দ করে নিচে চলো - high bit-এ
 * 1 নিচের bit-এর যেকোনো কিছুর চেয়ে ভালো (greedy)। প্রতি সংখ্যা O(31)।
 * Node আসে একটি preallocated pool থেকে (প্রতি node-এ malloc নয় - embedded-style)।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

#define BITS 31
typedef struct { int (*ch)[2]; int used; } BTrie;      /* node i-এর child ch[i][0], ch[i][1]; 0 = নেই */

static void bt_insert(BTrie *t, int x)
{
    int v = 0;
    for (int b = BITS - 1; b >= 0; b--) {
        int bit = x >> b & 1;
        if (!t->ch[v][bit]) { t->ch[v][bit] = t->used++; t->ch[t->ch[v][bit]][0] = t->ch[t->ch[v][bit]][1] = 0; }
        v = t->ch[v][bit];
    }
}
static int bt_best_xor(const BTrie *t, int x)
{
    int v = 0, r = 0;
    for (int b = BITS - 1; b >= 0; b--) {
        int want = !(x >> b & 1);                      /* বিপরীত bit XOR-এ 1 দেয় */
        if (t->ch[v][want]) { r |= 1 << b; v = t->ch[v][want]; }
        else v = t->ch[v][!want];
    }
    return r;
}

int max_xor(const int *a, int n)
{
    if (n < 2) return 0;
    BTrie t = {malloc((n * BITS + 1) * sizeof *t.ch), 1};
    t.ch[0][0] = t.ch[0][1] = 0;
    int best = 0;
    bt_insert(&t, a[0]);
    for (int i = 1; i < n; i++) {                      /* আগের সংখ্যার বিরুদ্ধে query করো, তারপর insert */
        int x = bt_best_xor(&t, a[i]);
        if (x > best) best = x;
        bt_insert(&t, a[i]);
    }
    free(t.ch);
    return best;
}

int main(void)
{
    int a[] = {3, 10, 5, 25, 2, 8};
    assert(max_xor(a, 6) == 28);
    int b[600];
    for (int it = 0; it < 300; it++) {
        int n = rnd(1, 600);
        for (int i = 0; i < n; i++) b[i] = rnd(0, rnd(0, 1) ? 1000 : 2000000000);
        int want = 0;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if ((b[i] ^ b[j]) > want) want = b[i] ^ b[j];
        assert(max_xor(b, n) == want);
    }
    printf("p30 OK\n");
    return 0;
}
