/* प्रश्न 30: ऐरे में दो संख्याओं का अधिकतम XOR (ऋणेतर, < 2^31)।
 *   [3, 10, 5, 25, 2, 8] -> 28  (5 XOR 25)
 * BINARY TRIE: हर संख्या को bit 30 से 0 तक bit दर bit insert करें।
 * Query x के लिए, हर level पर उल्टे bit को पसंद करते हुए नीचे चलें - high bit पर
 * 1 नीचे के bits की किसी भी चीज़ से बेहतर है (greedy)। हर संख्या O(31)।
 * Nodes एक preallocated pool से आते हैं (हर node पर malloc नहीं - embedded-style)।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

#define BITS 31
typedef struct { int (*ch)[2]; int used; } BTrie;      /* node i के children ch[i][0], ch[i][1]; 0 = कोई नहीं */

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
        int want = !(x >> b & 1);                      /* उल्टा bit XOR में 1 देता है */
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
    for (int i = 1; i < n; i++) {                      /* पहले की संख्याओं के विरुद्ध query करें, फिर insert */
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
