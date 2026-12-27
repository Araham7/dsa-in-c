/* Problem 03: Count how many times key occurs in a sorted array, and the number
 *             of elements in a value range [lo, hi], each in O(log n).
 *   count(key)        = upper_bound(key) - lower_bound(key)
 *   count in [lo, hi] = upper_bound(hi) - lower_bound(lo)
 */
#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

static int lb(const int *a, int n, int k) { int lo = 0, hi = n; while (lo < hi) { int m = lo + (hi - lo) / 2; if (a[m] < k) lo = m + 1; else hi = m; } return lo; }
static int ub(const int *a, int n, int k) { int lo = 0, hi = n; while (lo < hi) { int m = lo + (hi - lo) / 2; if (a[m] <= k) lo = m + 1; else hi = m; } return lo; }

int count_key(const int *a, int n, int k)           { return ub(a, n, k) - lb(a, n, k); }
int count_range(const int *a, int n, int lo, int hi) { return lo > hi ? 0 : ub(a, n, hi) - lb(a, n, lo); }

int main(void)
{
    int r[500];
    for (int t = 0; t < 400; t++) {
        int n = sc_rand(0, 500);
        for (int i = 0; i < n; i++) r[i] = sc_rand(-20, 20);
        qsort(r, n, sizeof(int), sc_cmp);
        int k = sc_rand(-22, 22), lo = sc_rand(-22, 22), hi = sc_rand(-22, 22);
        int c1 = 0, c2 = 0;
        for (int i = 0; i < n; i++) { c1 += r[i] == k; c2 += r[i] >= lo && r[i] <= hi; }
        assert(count_key(r, n, k) == c1 && count_range(r, n, lo, hi) == c2);
    }
    printf("p03 OK\n");
    return 0;
}
