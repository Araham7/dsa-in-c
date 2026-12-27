/*
 * 12_quickselect.c
 * ----------------
 * Topic : Find the k-th smallest element WITHOUT fully sorting.
 *
 * Partition like quick sort, but recurse into ONLY the side containing index k.
 *   average: n + n/2 + n/4 + ... = O(n)      worst: O(n^2) (random pivot avoids it)
 * Uses: median, top-k elements, percentiles.
 */

#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

static void swap(int *x, int *y) { int t = *x; *x = *y; *y = t; }

/* returns the value that would be at index k (0-based) if a were sorted; reorders a */
int quickselect(int *a, int n, int k)
{
    int lo = 0, hi = n - 1;
    while (lo < hi) {
        swap(&a[lo + sc_rand(0, hi - lo)], &a[hi]);   /* random pivot to the end */
        int pivot = a[hi], i = lo;
        for (int j = lo; j < hi; j++) if (a[j] < pivot) swap(&a[i++], &a[j]);
        swap(&a[i], &a[hi]);                           /* pivot now at its sorted index i */
        if (i == k) return a[i];
        if (k < i) hi = i - 1;                         /* only the needed side */
        else       lo = i + 1;
    }
    return a[lo];
}

int main(void)
{
    int a[] = {7, 10, 4, 3, 20, 15};
    printf("3rd smallest of {7,10,4,3,20,15} = %d\n", quickselect(a, 6, 2));
    for (int t = 0; t < 300; t++) {
        int n = sc_rand(1, 1000), b[1000], s[1000];
        for (int i = 0; i < n; i++) b[i] = s[i] = sc_rand(0, 100);
        qsort(s, n, sizeof(int), sc_cmp);
        int k = sc_rand(0, n - 1);
        assert(quickselect(b, n, k) == s[k]);
    }
    return 0;
}
