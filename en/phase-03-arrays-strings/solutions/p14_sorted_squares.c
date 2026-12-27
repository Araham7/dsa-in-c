/* Problem 14: Sorted array (may contain negatives) -> sorted array of squares, O(n).
 *   [-4,-1,0,3,10] -> [0,1,9,16,100]
 * The LARGEST square is at one of the two ends. Two pointers from the ends,
 * fill the result from the back.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "common_rand.h"

void sorted_squares(const int *a, int n, long long *out)
{
    int l = 0, r = n - 1;
    for (int k = n - 1; k >= 0; k--) {
        long long L = (long long)a[l] * a[l], R = (long long)a[r] * a[r];
        if (L > R) { out[k] = L; l++; }
        else       { out[k] = R; r--; }
    }
}

static int cmp(const void *x, const void *y) { int a = *(const int *)x, b = *(const int *)y; return (a > b) - (a < b); }

int main(void)
{
    int a[] = {-4, -1, 0, 3, 10};
    long long o[300];
    sorted_squares(a, 5, o);
    long long e[] = {0, 1, 9, 16, 100};
    for (int i = 0; i < 5; i++) assert(o[i] == e[i]);
    int r[300];
    for (int t = 0; t < 300; t++) {
        int n = rnd_range(1, 300);
        for (int i = 0; i < n; i++) r[i] = rnd_range(-1000, 1000);
        qsort(r, n, sizeof(int), cmp);
        sorted_squares(r, n, o);
        for (int i = 1; i < n; i++) assert(o[i - 1] <= o[i]);
    }
    printf("p14 OK\n");
    return 0;
}
