/*
 * 10_count_inversions.c
 * ---------------------
 * Topic : Merge sort par savaari karke O(n log n) mein INVERSIONS (pairs i < j
 *         jismein a[i] > a[j]) ginna.
 *
 * Inversions batate hain array "kitna unsorted" hai (0 = sorted, n(n-1)/2 = ulta).
 * Merge ke dauraan, jab hum RIGHT aadhe se a[j] lete hain jabki a[i..mid]
 * abhi bhi LEFT aadhe mein intezaar kar rahe hain, a[j] un SAB se chhota hai:
 *     ek step mein (mid - i + 1) inversions.
 */

#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

static long long merge_count(int *a, int lo, int mid, int hi, int *tmp)
{
    long long inv = 0;
    int i = lo, j = mid + 1, k = lo;
    while (i <= mid && j <= hi) {
        if (a[i] <= a[j]) tmp[k++] = a[i++];
        else { tmp[k++] = a[j++]; inv += mid - i + 1; }   /* a[j] har bache left item ko harata hai */
    }
    while (i <= mid) tmp[k++] = a[i++];
    while (j <= hi)  tmp[k++] = a[j++];
    for (k = lo; k <= hi; k++) a[k] = tmp[k];
    return inv;
}

static long long sort_count(int *a, int lo, int hi, int *tmp)
{
    if (lo >= hi) return 0;
    int mid = lo + (hi - lo) / 2;
    return sort_count(a, lo, mid, tmp) + sort_count(a, mid + 1, hi, tmp) + merge_count(a, lo, mid, hi, tmp);
}

long long count_inversions(int *a, int n)
{
    if (n < 2) return 0;
    int *tmp = malloc(n * sizeof *tmp);
    if (!tmp) return -1;
    long long r = sort_count(a, 0, n - 1, tmp);
    free(tmp);
    return r;
}

int main(void)
{
    int a[] = {2, 4, 1, 3, 5};                 /* inversions: (2,1) (4,1) (4,3) */
    assert(count_inversions(a, 5) == 3);
    for (int t = 0; t < 200; t++) {
        int n = sc_rand(0, 400), b[400];
        for (int i = 0; i < n; i++) b[i] = sc_rand(0, 50);
        long long brute = 0;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) brute += b[i] > b[j];
        assert(count_inversions(b, n) == brute);
    }
    int r[1000];
    for (int i = 0; i < 1000; i++) r[i] = 1000 - i;
    printf("reversed 1000 elements: %lld inversions (= 1000*999/2)\n", count_inversions(r, 1000));
    return 0;
}
