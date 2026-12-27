/* प्रश्न 25: औसत O(n) में k-वाँ सबसे बड़ा तत्व (quickselect), और
 *             "top k तत्व" (सभी, किसी भी क्रम में) उप-उत्पाद की तरह:
 *             index n-k चुनने के बाद, index >= n-k पर सब उससे >= हैं।
 */
#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

static void swap(int *x, int *y) { int t = *x; *x = *y; *y = t; }

int select_kth(int *a, int n, int idx)       /* sorted index idx पर मान; a को आंशिक रूप से क्रम देता है */
{
    int lo = 0, hi = n - 1;
    while (lo < hi) {
        swap(&a[lo + sc_rand(0, hi - lo)], &a[hi]);
        int p = a[hi], i = lo;
        for (int j = lo; j < hi; j++) if (a[j] < p) swap(&a[i++], &a[j]);
        swap(&a[i], &a[hi]);
        if (i == idx) return a[i];
        if (idx < i) hi = i - 1; else lo = i + 1;
    }
    return a[lo];
}

int kth_largest(int *a, int n, int k) { return select_kth(a, n, n - k); }

int main(void)
{
    int a[] = {3, 2, 1, 5, 6, 4};
    assert(kth_largest(a, 6, 2) == 5);
    int r[500], s[500];
    for (int t = 0; t < 400; t++) {
        int n = sc_rand(1, 500), k = 0;
        for (int i = 0; i < n; i++) s[i] = r[i] = sc_rand(0, 60);
        qsort(s, n, sizeof(int), sc_cmp);
        k = sc_rand(1, n);
        int v = kth_largest(r, n, k);
        assert(v == s[n - k]);
        for (int i = n - k; i < n; i++) assert(r[i] >= v);       /* top-k अंत में बैठते हैं */
        for (int i = 0; i < n - k; i++) assert(r[i] <= v);
    }
    printf("p25 OK\n");
    return 0;
}
