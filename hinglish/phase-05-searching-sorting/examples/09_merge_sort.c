/*
 * 09_merge_sort.c
 * ---------------
 * Topic : Merge sort - divide and conquer.
 *   1. array ko do aadhon mein todo
 *   2. har aadha sort karo (recursively)
 *   3. dono sorted aadhon ko MERGE karo (two pointers, Phase 3)
 * T(n) = 2T(n/2) + O(n) = HAMESHA O(n log n) (best = average = worst).
 * O(n) temporary buffer chahiye. STABLE (barabari par left aadhe se lo).
 *
 * Do versions:
 *   top-down  : recursive todna
 *   bottom-up : size 1, 2, 4, 8 ... ke runs loops se merge (bina recursion)
 */

#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

static void merge(int *a, int lo, int mid, int hi, int *tmp)   /* a[lo..mid] aur a[mid+1..hi] merge karo */
{
    int i = lo, j = mid + 1, k = lo;
    while (i <= mid && j <= hi) tmp[k++] = (a[i] <= a[j]) ? a[i++] : a[j++];   /* <= : stable */
    while (i <= mid) tmp[k++] = a[i++];
    while (j <= hi)  tmp[k++] = a[j++];
    for (k = lo; k <= hi; k++) a[k] = tmp[k];
}

static void msort(int *a, int lo, int hi, int *tmp)
{
    if (lo >= hi) return;                       /* 0 ya 1 element: pehle se sorted */
    int mid = lo + (hi - lo) / 2;
    msort(a, lo, mid, tmp);
    msort(a, mid + 1, hi, tmp);
    if (a[mid] <= a[mid + 1]) return;           /* optimisation: aadhe pehle se kram mein */
    merge(a, lo, mid, hi, tmp);
}

void merge_sort(int *a, int n)
{
    if (n < 2) return;
    int *tmp = malloc(n * sizeof *tmp);         /* poore sort ke liye EK buffer */
    if (!tmp) return;
    msort(a, 0, n - 1, tmp);
    free(tmp);
}

void merge_sort_bottom_up(int *a, int n)
{
    if (n < 2) return;
    int *tmp = malloc(n * sizeof *tmp);
    if (!tmp) return;
    for (int width = 1; width < n; width *= 2)               /* run length 1, 2, 4 ... */
        for (int lo = 0; lo < n - width; lo += 2 * width) {
            int mid = lo + width - 1;
            int hi = (lo + 2 * width - 1 < n - 1) ? lo + 2 * width - 1 : n - 1;
            merge(a, lo, mid, hi, tmp);
        }
    free(tmp);
}

int main(void)
{
    int demo[] = {38, 27, 43, 3, 9, 82, 10};
    merge_sort(demo, 7);
    for (int i = 0; i < 7; i++) printf("%d ", demo[i]);
    printf("\n");
    for (int t = 0; t < 300; t++) {
        int n = sc_rand(0, 3000);
        int *a = malloc((n + 1) * sizeof *a), *b = malloc((n + 1) * sizeof *b), *c = malloc((n + 1) * sizeof *c);
        if (!a || !b || !c) return 1;
        for (int i = 0; i < n; i++) a[i] = b[i] = c[i] = sc_rand(-50, 50);
        merge_sort(b, n);
        merge_sort_bottom_up(c, n);
        assert(sc_same_as_qsort(a, b, n) && sc_same_as_qsort(a, c, n));
        free(a); free(b); free(c);
    }
    return 0;
}
