/* Problem 11: Mountain array (strictly increases then strictly decreases).
 *             Return the SMALLEST index of key, or -1.
 *   1. binary search the peak (a[mid] < a[mid+1] -> go right)
 *   2. ascending binary search in [0, peak]
 *   3. if not found, DESCENDING binary search in [peak+1, n-1]
 * Three O(log n) searches.
 */
#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

int find_in_mountain(const int *a, int n, int key)
{
    int lo = 0, hi = n - 1;
    while (lo < hi) { int m = lo + (hi - lo) / 2; if (a[m] < a[m + 1]) lo = m + 1; else hi = m; }
    int peak = lo;
    lo = 0; hi = peak;
    while (lo <= hi) {                                    /* ascending part */
        int m = lo + (hi - lo) / 2;
        if (a[m] == key) return m;
        if (a[m] < key) lo = m + 1; else hi = m - 1;
    }
    lo = peak + 1; hi = n - 1;
    while (lo <= hi) {                                    /* descending part: comparisons flipped */
        int m = lo + (hi - lo) / 2;
        if (a[m] == key) return m;
        if (a[m] > key) lo = m + 1; else hi = m - 1;
    }
    return -1;
}

int main(void)
{
    int a[] = {1, 2, 3, 4, 5, 3, 1};
    assert(find_in_mountain(a, 7, 3) == 2 && find_in_mountain(a, 7, 6) == -1);
    int r[100];
    for (int t = 0; t < 400; t++) {
        int up = sc_rand(1, 50), down = sc_rand(1, 49), v = 0, n = 0;
        for (int i = 0; i < up; i++) { v += sc_rand(1, 3); r[n++] = v; }
        for (int i = 0; i < down; i++) { v -= sc_rand(1, 3); r[n++] = v; }
        for (int key = v - 3; key <= r[up - 1] + 1; key++) {
            int want = -1;
            for (int i = 0; i < n; i++) if (r[i] == key) { want = i; break; }
            assert(find_in_mountain(r, n, key) == want);
        }
    }
    printf("p11 OK\n");
    return 0;
}
