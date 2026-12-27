/* Problem 02: Search insert position. Sorted array of DISTINCT values: return the
 *             index of key, or where it would be inserted to keep order.
 *   [1,3,5,6]: 5 -> 2,  2 -> 1,  7 -> 4,  0 -> 0
 * That is exactly lower_bound.
 */
#include <stdio.h>
#include <assert.h>

int search_insert(const int *a, int n, int key)
{
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] < key) lo = mid + 1; else hi = mid;
    }
    return lo;
}

int main(void)
{
    int a[] = {1, 3, 5, 6};
    assert(search_insert(a, 4, 5) == 2 && search_insert(a, 4, 2) == 1);
    assert(search_insert(a, 4, 7) == 4 && search_insert(a, 4, 0) == 0);
    assert(search_insert(a, 0, 9) == 0);
    printf("p02 OK\n");
    return 0;
}
