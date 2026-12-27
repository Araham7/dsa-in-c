/* Example 09: Three things heaps are perfect for.
 *   (a) k largest of a STREAM with a size-k MIN-heap: the root is the k-th largest;
 *       a new item bigger than the root replaces it.  O(n log k), O(k) memory.
 *   (b) merge k sorted arrays: heap of (value, array id, index) - always pop the
 *       smallest front element.  O(N log k).  (This is how external sorting merges files.)
 *   (c) running median: a MAX-heap for the lower half, a MIN-heap for the upper half,
 *       sizes differ by at most 1.  Median from the tops in O(1); add in O(log n).
 * Each checked against brute force.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

/* a tiny generic-enough min-heap of long long keys (encode extra data in the key) */
typedef struct { long long a[100000]; int n; } MinH;
static void mh_push(MinH *h, long long x)
{
    int i = h->n++;
    h->a[i] = x;
    while (i && h->a[(i - 1) / 2] > h->a[i]) { long long t = h->a[i]; h->a[i] = h->a[(i - 1) / 2]; h->a[(i - 1) / 2] = t; i = (i - 1) / 2; }
}
static long long mh_pop(MinH *h)
{
    long long top = h->a[0];
    h->a[0] = h->a[--h->n];
    for (int i = 0;;) {
        int l = 2 * i + 1, r = l + 1, m = i;
        if (l < h->n && h->a[l] < h->a[m]) m = l;
        if (r < h->n && h->a[r] < h->a[m]) m = r;
        if (m == i) break;
        long long t = h->a[i]; h->a[i] = h->a[m]; h->a[m] = t; i = m;
    }
    return top;
}

static int cmp(const void *x, const void *y) { return (*(const int *)x > *(const int *)y) - (*(const int *)x < *(const int *)y); }

int main(void)
{
    static MinH h, lo_max, hi_min;                     /* lo_max stores NEGATED values = a max-heap */

    /* (a) k-th largest of a stream */
    int s[5000];
    for (int it = 0; it < 50; it++) {
        int n = rnd(1, 5000), k = rnd(1, 50);
        h.n = 0;
        for (int i = 0; i < n; i++) {
            s[i] = rnd(-10000, 10000);
            if (h.n < k) mh_push(&h, s[i]);
            else if (s[i] > h.a[0]) { mh_pop(&h); mh_push(&h, s[i]); }
        }
        qsort(s, n, sizeof(int), cmp);
        if (n >= k) assert(h.a[0] == s[n - k]);
    }

    /* (b) merge k sorted arrays. key = value * 2^20 + array_id * 2^10 + index, values small & non-negative */
    int arr[8][1000], len[8], out[8000], all[8000], total = 0;
    int k = 8;
    for (int a = 0; a < k; a++) {
        len[a] = rnd(0, 1000);
        for (int i = 0; i < len[a]; i++) all[total++] = arr[a][i] = rnd(0, 5000);
        qsort(arr[a], len[a], sizeof(int), cmp);
    }
    h.n = 0;
    for (int a = 0; a < k; a++) if (len[a]) mh_push(&h, ((long long)arr[a][0] << 20) | ((long long)a << 10) | 0);
    int m = 0;
    while (h.n) {
        long long x = mh_pop(&h);
        int a = (int)(x >> 10 & 1023), i = (int)(x & 1023);
        out[m++] = arr[a][i];
        if (i + 1 < len[a]) mh_push(&h, ((long long)arr[a][i + 1] << 20) | ((long long)a << 10) | (i + 1));
    }
    qsort(all, total, sizeof(int), cmp);
    assert(m == total);
    for (int i = 0; i < m; i++) assert(out[i] == all[i]);

    /* (c) running median (as 2*median to stay in integers) */
    int seen[3000];
    for (int i = 0; i < 3000; i++) {
        int x = rnd(-1000, 1000);
        seen[i] = x;
        if (lo_max.n == 0 || x <= -lo_max.a[0]) mh_push(&lo_max, -x); else mh_push(&hi_min, x);
        if (lo_max.n > hi_min.n + 1) mh_push(&hi_min, -mh_pop(&lo_max));      /* rebalance sizes */
        else if (hi_min.n > lo_max.n) mh_push(&lo_max, -mh_pop(&hi_min));
        long long twice = lo_max.n > hi_min.n ? -2 * lo_max.a[0] : -lo_max.a[0] + hi_min.a[0];
        if (i % 97 == 0) {
            int c[3000];
            for (int j = 0; j <= i; j++) c[j] = seen[j];
            qsort(c, i + 1, sizeof(int), cmp);
            long long want = (i + 1) % 2 ? 2LL * c[i / 2] : (long long)c[i / 2] + c[i / 2 + 1];
            assert(twice == want);
        }
    }
    printf("k-th largest, k-way merge and running median OK\n");
    return 0;
}
