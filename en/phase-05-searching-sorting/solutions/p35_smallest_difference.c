/* Problem 35: Smallest |a[i] - b[j]| between two arrays.
 *   [1,3,15,11,2], [23,127,235,19,8] -> 3  (11 and 8)
 * Sort both; walk them together, always advancing the pointer at the smaller value
 * (moving the larger one can only increase the difference).  O(n log n + m log m)
 */
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <assert.h>
#include "sort_check.h"

long long smallest_diff(int *a, int n, int *b, int m)
{
    qsort(a, n, sizeof *a, sc_cmp);
    qsort(b, m, sizeof *b, sc_cmp);
    int i = 0, j = 0;
    long long best = LLONG_MAX;
    while (i < n && j < m) {
        long long d = (long long)a[i] - b[j];
        if (llabs(d) < best) best = llabs(d);
        if (d < 0) i++; else if (d > 0) j++; else return 0;
    }
    return best;
}

int main(void)
{
    int a[] = {1, 3, 15, 11, 2}, b[] = {23, 127, 235, 19, 8};
    assert(smallest_diff(a, 5, b, 5) == 3);
    int x[100], y[100];
    for (int t = 0; t < 500; t++) {
        int n = sc_rand(1, 100), m = sc_rand(1, 100);
        for (int i = 0; i < n; i++) x[i] = sc_rand(-1000, 1000);
        for (int i = 0; i < m; i++) y[i] = sc_rand(-1000, 1000);
        long long want = LLONG_MAX;
        for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) if (llabs((long long)x[i] - y[j]) < want) want = llabs((long long)x[i] - y[j]);
        assert(smallest_diff(x, n, y, m) == want);
    }
    printf("p35 OK\n");
    return 0;
}
