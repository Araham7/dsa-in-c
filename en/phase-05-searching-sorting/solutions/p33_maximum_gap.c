/* Problem 33: Maximum gap between successive elements in SORTED order, in O(n)
 *             time (no full sort).   [3,6,9,1] -> 3
 * Pigeonhole / bucket idea: with n numbers in [mn, mx], the maximum gap is at
 * least ceil((mx - mn) / (n - 1)). Use buckets of that size: two numbers in the
 * SAME bucket differ by less than the bucket size, so the answer is always
 * between buckets. Keep only each bucket's min and max; scan the buckets.
 */
#include <stdio.h>
#include <limits.h>
#include <assert.h>
#include "sort_check.h"

int max_gap(const int *a, int n)
{
    if (n < 2) return 0;
    int mn = a[0], mx = a[0];
    for (int i = 1; i < n; i++) { if (a[i] < mn) mn = a[i]; if (a[i] > mx) mx = a[i]; }
    if (mn == mx) return 0;
    long long size = ((long long)mx - mn + n - 2) / (n - 1);       /* ceil */
    if (size == 0) size = 1;
    int buckets = (int)(((long long)mx - mn) / size) + 1;
    int *bmin = malloc(buckets * sizeof *bmin), *bmax = malloc(buckets * sizeof *bmax);
    if (!bmin || !bmax) { free(bmin); free(bmax); return -1; }
    for (int b = 0; b < buckets; b++) { bmin[b] = INT_MAX; bmax[b] = INT_MIN; }
    for (int i = 0; i < n; i++) {
        int b = (int)(((long long)a[i] - mn) / size);
        if (a[i] < bmin[b]) bmin[b] = a[i];
        if (a[i] > bmax[b]) bmax[b] = a[i];
    }
    int best = 0, prev = mn;
    for (int b = 0; b < buckets; b++) {
        if (bmin[b] == INT_MAX) continue;               /* empty bucket */
        if (bmin[b] - prev > best) best = bmin[b] - prev;
        prev = bmax[b];
    }
    free(bmin); free(bmax);
    return best;
}

int main(void)
{
    int a[] = {3, 6, 9, 1}, b[] = {10};
    assert(max_gap(a, 4) == 3 && max_gap(b, 1) == 0);
    int r[500], s[500];
    for (int t = 0; t < 500; t++) {
        int n = sc_rand(1, 500);
        for (int i = 0; i < n; i++) s[i] = r[i] = sc_rand(0, t % 2 ? 100 : 1000000000);
        qsort(s, n, sizeof(int), sc_cmp);
        int want = 0;
        for (int i = 1; i < n; i++) if (s[i] - s[i - 1] > want) want = s[i] - s[i - 1];
        assert(max_gap(r, n) == want);
    }
    printf("p33 OK\n");
    return 0;
}
