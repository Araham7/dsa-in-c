/* Problem 05: Minimum of a rotated sorted array that MAY CONTAIN DUPLICATES.
 *   [2,2,2,0,1] -> 0,  [1,3,3] -> 1,  [3,1,3,3,3] -> 1
 * Compare a[mid] with a[hi]:
 *   a[mid] > a[hi] -> minimum is right of mid
 *   a[mid] < a[hi] -> minimum is at mid or left of it
 *   equal          -> can't tell which side; safely drop hi (hi--), because
 *                     a[mid] has the same value and is still in the range.
 * Average O(log n); worst case O(n) (e.g. all equal) - unavoidable with duplicates.
 */
#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

int find_min(const int *a, int n)
{
    int lo = 0, hi = n - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] > a[hi]) lo = mid + 1;
        else if (a[mid] < a[hi]) hi = mid;
        else hi--;
    }
    return a[lo];
}

int main(void)
{
    int a[] = {2, 2, 2, 0, 1}, b[] = {1, 3, 3}, c[] = {3, 1, 3, 3, 3};
    assert(find_min(a, 5) == 0 && find_min(b, 3) == 1 && find_min(c, 5) == 1);
    int base[50], r[50];
    for (int t = 0; t < 300; t++) {
        int n = sc_rand(1, 50);
        for (int i = 0; i < n; i++) base[i] = sc_rand(0, 5);
        qsort(base, n, sizeof(int), sc_cmp);
        int rot = sc_rand(0, n - 1);
        for (int i = 0; i < n; i++) r[i] = base[(i + rot) % n];
        assert(find_min(r, n) == base[0]);
    }
    printf("p05 OK\n");
    return 0;
}
