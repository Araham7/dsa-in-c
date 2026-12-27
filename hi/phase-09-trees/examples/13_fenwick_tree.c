/* उदाहरण 13: FENWICK tree (Binary Indexed Tree) - updates के साथ prefix sums।
 *
 * bit[i] (1-indexed) i पर ख़त्म होने वाले लंबाई lowbit(i) = i & -i के block का
 * योग रखता है:
 *   i = 12 = 0b1100 -> lowbit 4 -> bit[12] = a[9..12]
 *   prefix(13): bit[13] + bit[12] + bit[8]     (13 -> 12 -> 8 -> 0: सबसे नीचे का set bit हटाएँ)
 *   add(5, x):  bit[5], bit[6], bit[8], bit[16] ... (5 -> 6 -> 8 -> 16: सबसे नीचे का set bit जोड़ें)
 * दोनों O(log n), ~10 lines code, n+1 ints मेमोरी। Segment tree से कम
 * शक्तिशाली (+ जैसा invertible operation चाहिए), पर छोटा और तेज़।
 *
 * दिखाया गया: point add + range sum; range add + point query (differences रखें);
 * O(n log n) में ऐरे के INVERSIONS गिनना।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

typedef struct { long long *t; int n; } BIT;

BIT bit_new(int n) { BIT b = {calloc(n + 1, sizeof(long long)), n}; return b; }
void bit_add(BIT *b, int i, long long x) { for (; i <= b->n; i += i & -i) b->t[i] += x; }   /* i 1-based है */
long long bit_prefix(const BIT *b, int i) { long long s = 0; for (; i > 0; i -= i & -i) s += b->t[i]; return s; }
long long bit_range(const BIT *b, int l, int r) { return bit_prefix(b, r) - bit_prefix(b, l - 1); }

/* inversions: i < j वाली जोड़ियाँ जहाँ a[i] > a[j]। बाएँ से दाएँ scan करें; हर a[j] के लिए
 * गिनें कितने पहले के मान बड़े हैं = (अब तक j) - (पहले के मान <= a[j]) */
long long inversions(const int *a, int n, int maxv)    /* मान 1..maxv में */
{
    BIT b = bit_new(maxv);
    long long inv = 0;
    for (int j = 0; j < n; j++) {
        inv += j - bit_prefix(&b, a[j]);
        bit_add(&b, a[j], 1);
    }
    free(b.t);
    return inv;
}

int main(void)
{
    int n = 1000;
    BIT b = bit_new(n);
    long long ref[1001] = {0};
    for (int q = 0; q < 20000; q++) {                  /* point add, range sum */
        int i = rnd(1, n);
        if (rnd(0, 1)) { int x = rnd(-50, 50); bit_add(&b, i, x); ref[i] += x; }
        else { int r = rnd(i, n); long long w = 0; for (int k = i; k <= r; k++) w += ref[k]; assert(bit_range(&b, i, r) == w); }
    }
    free(b.t);

    BIT d = bit_new(n + 1);                            /* range add, point query: DIFFERENCES रखें */
    for (int i = 0; i <= n; i++) ref[i] = 0;
    for (int q = 0; q < 20000; q++) {
        int l = rnd(1, n);
        if (rnd(0, 1)) { int r = rnd(l, n), x = rnd(-50, 50); bit_add(&d, l, x); bit_add(&d, r + 1, -x); for (int k = l; k <= r; k++) ref[k] += x; }
        else assert(bit_prefix(&d, l) == ref[l]);      /* l पर मान = differences का prefix sum */
    }
    free(d.t);

    int a[3000];
    for (int it = 0; it < 50; it++) {
        int m = rnd(0, 3000);
        for (int i = 0; i < m; i++) a[i] = rnd(1, 100);
        long long want = 0;
        for (int i = 0; i < m; i++) for (int j = i + 1; j < m; j++) want += a[i] > a[j];
        assert(inversions(a, m, 100) == want);
    }
    printf("Fenwick tree OK (point/range updates and inversion count)\n");
    return 0;
}
