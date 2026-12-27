/* Problem 30: Maximum XOR of two numbers in an array (non-negative, < 2^31).
 *   [3, 10, 5, 25, 2, 8] -> 28  (5 XOR 25)
 * BINARY TRIE: insert each number bit by bit from bit 30 down to 0.
 * For a query x, walk down preferring the OPPOSITE bit at every level - a 1 at
 * a high bit beats anything in the lower bits (greedy). O(31) per number.
 * Nodes come from a preallocated pool (no malloc per node - embedded-style).
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

#define BITS 31
typedef struct { int (*ch)[2]; int used; } BTrie;      /* node i has children ch[i][0], ch[i][1]; 0 = none */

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
        int want = !(x >> b & 1);                      /* the opposite bit gives a 1 in the XOR */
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
    for (int i = 1; i < n; i++) {                      /* query against the EARLIER numbers, then insert */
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
