/* Problem 13: a has m sorted elements followed by n empty slots; b has n sorted
 *             elements. Merge b into a, in place.
 *   a = [1,2,3,_,_,_], b = [2,5,6] -> [1,2,2,3,5,6]
 * Fill from the BACK: the largest remaining element goes to the last free slot.
 * Writing from the back never overwrites an unread element of a. O(m+n), O(1).
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "common_rand.h"

void merge_back(int *a, int m, const int *b, int n)
{
    int i = m - 1, j = n - 1, k = m + n - 1;
    while (j >= 0) {                           /* when b is used up, a is already in place */
        if (i >= 0 && a[i] > b[j]) a[k--] = a[i--];
        else                       a[k--] = b[j--];
    }
}

static int cmp(const void *x, const void *y) { int a = *(const int *)x, b = *(const int *)y; return (a > b) - (a < b); }

int main(void)
{
    int a[6] = {1, 2, 3}, b[] = {2, 5, 6};
    merge_back(a, 3, b, 3);
    int e[] = {1, 2, 2, 3, 5, 6};
    for (int i = 0; i < 6; i++) assert(a[i] == e[i]);

    int x[200], y[100], z[200];
    for (int t = 0; t < 300; t++) {
        int m = rnd_range(0, 100), n = rnd_range(0, 100);
        for (int i = 0; i < m; i++) x[i] = rnd_range(-50, 50);
        for (int i = 0; i < n; i++) y[i] = rnd_range(-50, 50);
        qsort(x, m, sizeof(int), cmp);
        qsort(y, n, sizeof(int), cmp);
        for (int i = 0; i < m; i++) z[i] = x[i];
        for (int i = 0; i < n; i++) z[m + i] = y[i];
        qsort(z, m + n, sizeof(int), cmp);
        merge_back(x, m, y, n);
        for (int i = 0; i < m + n; i++) assert(x[i] == z[i]);
    }
    printf("p13 OK\n");
    return 0;
}
