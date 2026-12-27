/* Problem 34: Count UNIQUE pairs (x, y) of values in the array with y - x == k
 *             (k >= 0).  [3,1,4,1,5], k = 2 -> 2  ((1,3) and (3,5))
 * Sort; two pointers i <= j moving forward:
 *   diff < k -> j++,  diff > k -> i++,  diff == k -> count, skip duplicates.
 * O(n log n). (k = 0 counts values appearing at least twice.)
 */
#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

int count_pairs(int *a, int n, int k)
{
    qsort(a, n, sizeof *a, sc_cmp);
    int i = 0, j = 1, c = 0;
    while (i < n && j < n) {
        if (i == j || a[j] - a[i] < k) j++;
        else if (a[j] - a[i] > k) i++;
        else {
            c++;
            int x = a[i];
            while (i < n && a[i] == x) i++;          /* next distinct x */
            if (j <= i) j = i + 1;
        }
    }
    return c;
}

int main(void)
{
    int a[] = {3, 1, 4, 1, 5}, b[] = {1, 3, 1, 5, 4};
    assert(count_pairs(a, 5, 2) == 2 && count_pairs(b, 5, 0) == 1);
    int r[100];
    for (int t = 0; t < 500; t++) {
        int n = sc_rand(1, 100), k = sc_rand(0, 6);
        for (int i = 0; i < n; i++) r[i] = sc_rand(0, 30);
        int cnt[31] = {0}, want = 0;
        for (int i = 0; i < n; i++) cnt[r[i]]++;
        for (int x = 0; x <= 30; x++) {
            if (!cnt[x]) continue;
            if (k == 0) want += cnt[x] >= 2;
            else if (x + k <= 30 && cnt[x + k]) want++;
        }
        assert(count_pairs(r, n, k) == want);
    }
    printf("p34 OK\n");
    return 0;
}
