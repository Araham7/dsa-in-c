/* Problem 06: Find a peak: an index i with a[i] > its neighbours (outside the
 *             array counts as -infinity). Adjacent values are different.
 *   [1,2,3,1] -> 2,   [1,2,1,3,5,6,4] -> 1 or 5
 * If a[mid] < a[mid+1], we are walking UPHILL: a peak must exist to the right
 * (the slope has to come down somewhere, or the array ends). Else one is at mid
 * or to the left. O(log n).
 */
#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

int find_peak(const int *a, int n)
{
    int lo = 0, hi = n - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] < a[mid + 1]) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

static int is_peak(const int *a, int n, int i)
{
    return (i == 0 || a[i] > a[i - 1]) && (i == n - 1 || a[i] > a[i + 1]);
}

int main(void)
{
    int a[] = {1, 2, 3, 1};
    assert(find_peak(a, 4) == 2);
    int r[200];
    for (int t = 0; t < 1000; t++) {
        int n = sc_rand(1, 200);
        r[0] = sc_rand(0, 100);
        for (int i = 1; i < n; i++) { do r[i] = sc_rand(0, 100); while (r[i] == r[i - 1]); }
        assert(is_peak(r, n, find_peak(r, n)));
    }
    printf("p06 OK\n");
    return 0;
}
