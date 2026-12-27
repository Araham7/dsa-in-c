/* Problem 09: Strictly increasing positive integers; find the k-th positive
 *             integer that is MISSING.  [2,3,4,7,11], k = 5 -> 9
 *   missing numbers before index i = a[i] - (i + 1)  (non-decreasing in i)
 *   Binary search the first index where missing >= k; answer = that index + k.
 */
#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

int kth_missing(const int *a, int n, int k)
{
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] - (mid + 1) < k) lo = mid + 1;
        else hi = mid;
    }
    return lo + k;            /* lo numbers of the array are below the answer */
}

int main(void)
{
    int a[] = {2, 3, 4, 7, 11}, b[] = {1, 2, 3, 4};
    assert(kth_missing(a, 5, 5) == 9 && kth_missing(b, 4, 2) == 6);
    int r[100];
    for (int t = 0; t < 300; t++) {
        int n = sc_rand(0, 100), v = 0;
        for (int i = 0; i < n; i++) { v += sc_rand(1, 3); r[i] = v; }
        int k = sc_rand(1, 50), missing = 0, x = 0, idx = 0;
        while (missing < k) { x++; if (idx < n && r[idx] == x) idx++; else missing++; }
        assert(kth_missing(r, n, k) == x);
    }
    printf("p09 OK\n");
    return 0;
}
