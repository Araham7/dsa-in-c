/*
 * 12_quickselect.c
 * ----------------
 * বিষয় : পুরো sort না করে k-তম ক্ষুদ্রতম উপাদান খোঁজো।
 *
 * Quick sort-এর মতো partition করো, কিন্তু শুধু index k-ওয়ালা দিকে recurse করো।
 *   গড়: n + n/2 + n/4 + ... = O(n)      সবচেয়ে খারাপ: O(n^2) (random pivot এড়ায়)
 * ব্যবহার: median, top-k উপাদান, percentile।
 */

#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

static void swap(int *x, int *y) { int t = *x; *x = *y; *y = t; }

/* a sorted হলে index k (0-based)-এ যে মান থাকত তা ফেরত দেয়; a পুনর্বিন্যাস করে */
int quickselect(int *a, int n, int k)
{
    int lo = 0, hi = n - 1;
    while (lo < hi) {
        swap(&a[lo + sc_rand(0, hi - lo)], &a[hi]);   /* random pivot শেষে */
        int pivot = a[hi], i = lo;
        for (int j = lo; j < hi; j++) if (a[j] < pivot) swap(&a[i++], &a[j]);
        swap(&a[i], &a[hi]);                           /* pivot এখন sorted index i-তে */
        if (i == k) return a[i];
        if (k < i) hi = i - 1;                         /* শুধু দরকারি দিক */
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
