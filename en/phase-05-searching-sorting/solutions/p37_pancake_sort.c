/* Problem 37: Pancake sorting. The only allowed operation is flip(k): reverse
 *             the first k elements (a spatula under the k-th pancake).
 *             Sort using at most 2n flips; record the flips.
 * For size = n down to 2:
 *   find the index m of the largest among the first 'size' elements
 *   flip(m + 1)  -> brings it to the top
 *   flip(size)   -> sends it to the bottom of the unsorted part
 */
#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

static void flip(int *a, int k) { for (int l = 0, r = k - 1; l < r; l++, r--) { int t = a[l]; a[l] = a[r]; a[r] = t; } }

int pancake_sort(int *a, int n, int *flips)
{
    int f = 0;
    for (int size = n; size > 1; size--) {
        int m = 0;
        for (int i = 1; i < size; i++) if (a[i] > a[m]) m = i;
        if (m == size - 1) continue;                  /* already at the bottom */
        if (m > 0) { flip(a, m + 1); flips[f++] = m + 1; }
        flip(a, size); flips[f++] = size;
    }
    return f;
}

int main(void)
{
    int a[200], b[200], c[200], flips[400];
    for (int t = 0; t < 300; t++) {
        int n = sc_rand(0, 200);
        for (int i = 0; i < n; i++) a[i] = b[i] = c[i] = sc_rand(0, 50);
        int f = pancake_sort(b, n, flips);
        assert(f <= 2 * n && sc_same_as_qsort(a, b, n));
        for (int i = 0; i < f; i++) flip(c, flips[i]);          /* replaying the flips sorts the copy */
        assert(memcmp(b, c, n * sizeof(int)) == 0);
    }
    printf("p37 OK\n");
    return 0;
}
