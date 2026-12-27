/* Problem 08: Sorted array where every value appears exactly TWICE except one.
 *             Find the single one in O(log n) (XOR would be O(n)).
 *   [1,1,2,3,3,4,4,8,8] -> 2
 * Before the single element, pairs start at EVEN indices (a[2k] == a[2k+1]).
 * After it, pairs start at odd indices. Binary search for where that breaks:
 *   make mid even; if a[mid] == a[mid+1], the single is to the right (lo = mid + 2)
 *   else it is at mid or to the left (hi = mid).
 */
#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

int single(const int *a, int n)
{
    int lo = 0, hi = n - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (mid % 2 == 1) mid--;                 /* pair should start at an even index */
        if (a[mid] == a[mid + 1]) lo = mid + 2;
        else hi = mid;
    }
    return a[lo];
}

int main(void)
{
    int a[] = {1, 1, 2, 3, 3, 4, 4, 8, 8};
    assert(single(a, 9) == 2);
    for (int t = 0; t < 500; t++) {
        int pairs = sc_rand(0, 40), r[81], n = 0, v = 0;
        int pos = sc_rand(0, pairs), s = 0;
        for (int p = 0; p <= pairs; p++) {
            v += sc_rand(1, 3);
            if (p == pos) { r[n++] = v; s = v; }
            else { r[n++] = v; r[n++] = v; }
        }
        assert(single(r, n) == s);
    }
    printf("p08 OK\n");
    return 0;
}
