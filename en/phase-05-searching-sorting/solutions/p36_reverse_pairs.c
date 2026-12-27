/* Problem 36: Count "important reverse pairs": i < j and a[i] > 2 * a[j].
 *   [1,3,2,3,1] -> 2,   [2,4,3,5,1] -> 3
 * Merge sort again. Before merging two SORTED halves, count with two pointers:
 *   for each i in the left half, advance j in the right half while
 *   a[i] > 2 * a[j]; then (j - mid) right elements pair with a[i].
 *   Because both halves are sorted, j never moves back -> O(n) per level.
 * Use long long for 2 * a[j] (overflow!).  Total O(n log n).
 */
#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

static long long sort_count(int *a, int *t, int lo, int hi)
{
    if (hi - lo < 2) return 0;
    int mid = lo + (hi - lo) / 2;
    long long c = sort_count(a, t, lo, mid) + sort_count(a, t, mid, hi);
    for (int i = lo, j = mid; i < mid; i++) {
        while (j < hi && (long long)a[i] > 2LL * a[j]) j++;
        c += j - mid;
    }
    int i = lo, j = mid, k = lo;                       /* ordinary merge */
    while (i < mid && j < hi) t[k++] = a[i] <= a[j] ? a[i++] : a[j++];
    while (i < mid) t[k++] = a[i++];
    while (j < hi) t[k++] = a[j++];
    memcpy(a + lo, t + lo, (hi - lo) * sizeof *a);
    return c;
}

long long reverse_pairs(int *a, int n)
{
    int *t = malloc((n + 1) * sizeof *t);
    if (!t) return -1;
    long long c = sort_count(a, t, 0, n);
    free(t);
    return c;
}

int main(void)
{
    int a[] = {1, 3, 2, 3, 1}, b[] = {2, 4, 3, 5, 1};
    assert(reverse_pairs(a, 5) == 2 && reverse_pairs(b, 5) == 3);
    int big[] = {2147483647, 2147483647, -2147483647 - 1, -2147483647 - 1};
    /* pairs: each MAX with each MIN (4), and also MIN > 2*MIN since 2*MIN is even more negative (1) */
    assert(reverse_pairs(big, 4) == 5);               /* needs long long arithmetic */
    int r[300];
    for (int t = 0; t < 300; t++) {
        int n = sc_rand(0, 300);
        long long want = 0;
        for (int i = 0; i < n; i++) r[i] = sc_rand(-50, 50);
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) want += (long long)r[i] > 2LL * r[j];
        assert(reverse_pairs(r, n) == want);
    }
    printf("p36 OK\n");
    return 0;
}
