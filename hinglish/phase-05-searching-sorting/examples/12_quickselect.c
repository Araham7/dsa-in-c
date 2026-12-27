/*
 * 12_quickselect.c
 * ----------------
 * Topic : Poora sort kiye BINA k-th sabse chhota element dhoondho.
 *
 * Quick sort ki tarah partition karo, par SIRF index k wale side mein recurse karo.
 *   average: n + n/2 + n/4 + ... = O(n)      worst: O(n^2) (random pivot ise rokta hai)
 * Upyog: median, top-k elements, percentiles.
 */

#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

static void swap(int *x, int *y) { int t = *x; *x = *y; *y = t; }

/* woh value return karta hai jo a sorted hone par index k (0-based) par hoti; a ko dobara jamaata hai */
int quickselect(int *a, int n, int k)
{
    int lo = 0, hi = n - 1;
    while (lo < hi) {
        swap(&a[lo + sc_rand(0, hi - lo)], &a[hi]);   /* random pivot aakhir mein */
        int pivot = a[hi], i = lo;
        for (int j = lo; j < hi; j++) if (a[j] < pivot) swap(&a[i++], &a[j]);
        swap(&a[i], &a[hi]);                           /* pivot ab apne sorted index i par */
        if (i == k) return a[i];
        if (k < i) hi = i - 1;                         /* sirf zaroori side */
        else       lo = i + 1;
    }
    return a[lo];
}

int main(void)
{
    int a[] = {7, 10, 4, 3, 20, 15};
    printf("3rd smallest of {7,10,4,3,20,15} = %d\n", quickselect(a, 6, 2));
    for (int t = 0; t < 300; t++) {
        int n = sc_rand(1, 1000), b[1000], s[1000];
        for (int i = 0; i < n; i++) b[i] = s[i] = sc_rand(0, 100);
        qsort(s, n, sizeof(int), sc_cmp);
        int k = sc_rand(0, n - 1);
        assert(quickselect(b, n, k) == s[k]);
    }
    return 0;
}
