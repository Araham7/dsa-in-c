/* Example 14: k-th smallest in WORST-CASE O(n): MEDIAN OF MEDIANS.
 *
 * Quickselect (Phase 5) is O(n) on average but O(n^2) with unlucky pivots.
 * Guarantee a good pivot:
 *   1. split into groups of 5, find each group's median (sort 5 items)
 *   2. RECURSIVELY find the median of those n/5 medians -> pivot
 *   3. partition around it (three-way: <, ==, >) and recurse into ONE side
 * The pivot is guaranteed to have at least ~30% of the elements on each side, so
 *   T(n) <= T(n/5) + T(7n/10) + O(n)  ->  O(n)   (because 1/5 + 7/10 < 1)
 * Real life: rarely used directly (constant factor is large), but it's the proof
 * that selection is linear, and C++'s nth_element falls back to a similar idea.
 * Checked against sorting.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "../solutions/rnd.h"

static void isort(int *a, int n) { for (int i = 1; i < n; i++) for (int j = i; j > 0 && a[j] < a[j - 1]; j--) { int t = a[j]; a[j] = a[j - 1]; a[j - 1] = t; } }

int select_k(int *a, int n, int k)                     /* k is 0-based; a is reordered */
{
    for (;;) {
        if (n <= 10) { isort(a, n); return a[k]; }
        int g = (n + 4) / 5, *med = malloc(g * sizeof(int));
        for (int i = 0; i < g; i++) {
            int lo = 5 * i, len = n - lo < 5 ? n - lo : 5;
            isort(a + lo, len);
            med[i] = a[lo + len / 2];
        }
        int pivot = select_k(med, g, g / 2);           /* median of medians */
        free(med);
        int lt = 0, gt = 0;                            /* three-way partition into a temporary buffer */
        int *buf = malloc(n * sizeof(int));
        for (int i = 0; i < n; i++) if (a[i] < pivot) buf[lt++] = a[i];
        int eq_start = lt;
        for (int i = 0; i < n; i++) if (a[i] == pivot) buf[lt++] = a[i];
        int gt_start = lt;
        for (int i = 0; i < n; i++) if (a[i] > pivot) { buf[gt_start + gt] = a[i]; gt++; }
        memcpy(a, buf, n * sizeof(int));
        free(buf);
        if (k < eq_start) n = eq_start;                /* answer in the "<" part */
        else if (k < gt_start) return pivot;           /* it IS the pivot */
        else { a += gt_start; k -= gt_start; n = gt; } /* answer in the ">" part */
    }
}

static int cmp(const void *x, const void *y) { int a = *(const int *)x, b = *(const int *)y; return (a > b) - (a < b); }

int main(void)
{
    static int a[20000], b[20000], c[20000];
    for (int it = 0; it < 200; it++) {
        int n = rnd(1, 20000);
        for (int i = 0; i < n; i++) a[i] = b[i] = rnd(0, 2) ? rnd(-100, 100) : rnd(-1000000, 1000000);
        if (it % 10 == 0) for (int i = 0; i < n; i++) a[i] = b[i] = i;          /* sorted input: no problem */
        qsort(b, n, sizeof(int), cmp);
        for (int q = 0; q < 5; q++) {
            int k = rnd(0, n - 1);
            memcpy(c, a, n * sizeof(int));
            assert(select_k(c, n, k) == b[k]);
        }
    }
    printf("median of medians OK\n");
    return 0;
}
