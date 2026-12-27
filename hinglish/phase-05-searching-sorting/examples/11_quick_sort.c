/*
 * 11_quick_sort.c
 * ---------------
 * Topic : Quick sort - ek PIVOT chuno, PARTITION karo (chhote left, bade right),
 *         phir dono sides recursively sort karo. Merge step ki zaroorat nahi.
 *
 *   average O(n log n), worst O(n^2) (jab pivots hamesha min/max hon,
 *   jaise sorted input par pehle-element pivot). In place, stable NAHI.
 *
 * Chaar variants:
 *   lomuto  : pivot = aakhri element; saral; bahut duplicates ke saath dheema
 *   hoare   : dono siron se do pointers; kam swaps
 *   random  : random pivot -> worst case behad asambhav ban jaata hai
 *   3-way   : < pivot | == pivot | > pivot (Dutch flag) -> duplicates ke saath tez
 */

#include <stdio.h>
#include <assert.h>
#include <time.h>
#include "sort_check.h"

static long long cmps;
static void swap(int *x, int *y) { int t = *x; *x = *y; *y = t; }

/* ---- Lomuto ---- */
static int lomuto_partition(int *a, int lo, int hi)
{
    int pivot = a[hi], i = lo;                 /* a[lo..i-1] < pivot */
    for (int j = lo; j < hi; j++) { cmps++; if (a[j] < pivot) swap(&a[i++], &a[j]); }
    swap(&a[i], &a[hi]);                       /* pivot apni aakhri jagah par */
    return i;
}
void quick_lomuto(int *a, int lo, int hi)
{
    if (lo >= hi) return;
    int p = lomuto_partition(a, lo, hi);
    quick_lomuto(a, lo, p - 1);
    quick_lomuto(a, p + 1, hi);
}

/* ---- Hoare (beech ke pivot ke saath) ---- */
static int hoare_partition(int *a, int lo, int hi)
{
    int pivot = a[lo + (hi - lo) / 2], i = lo - 1, j = hi + 1;
    for (;;) {
        do { i++; cmps++; } while (a[i] < pivot);
        do { j--; cmps++; } while (a[j] > pivot);
        if (i >= j) return j;                  /* a[lo..j] <= pivot <= a[j+1..hi] */
        swap(&a[i], &a[j]);
    }
}
void quick_hoare(int *a, int lo, int hi)
{
    if (lo >= hi) return;
    int p = hoare_partition(a, lo, hi);
    quick_hoare(a, lo, p);                     /* dhyaan: p, p - 1 nahi */
    quick_hoare(a, p + 1, hi);
}

/* ---- Random pivot + 3-way partition + chhote side par recurse ---- */
void quick_3way(int *a, int lo, int hi)
{
    while (lo < hi) {
        swap(&a[lo + sc_rand(0, hi - lo)], &a[lo]);     /* random pivot aage */
        int pivot = a[lo], lt = lo, i = lo + 1, gt = hi;
        while (i <= gt) {                               /* Dutch flag */
            cmps++;
            if (a[i] < pivot) swap(&a[lt++], &a[i++]);
            else if (a[i] > pivot) swap(&a[i], &a[gt--]);
            else i++;
        }
        /* a[lo..lt-1] < pivot, a[lt..gt] == pivot, a[gt+1..hi] > pivot */
        if (lt - lo < hi - gt) { quick_3way(a, lo, lt - 1); lo = gt + 1; }   /* chhote side par recurse, bade side par loop */
        else                   { quick_3way(a, gt + 1, hi); hi = lt - 1; }   /* -> stack depth O(log n) */
    }
}

int main(void)
{
    for (int t = 0; t < 200; t++) {
        int n = sc_rand(0, 2000), a[2000], b[2000], c[2000], d[2000];
        for (int i = 0; i < n; i++) a[i] = b[i] = c[i] = d[i] = sc_rand(-30, 30);
        quick_lomuto(b, 0, n - 1);
        quick_hoare(c, 0, n - 1);
        quick_3way(d, 0, n - 1);
        assert(sc_same_as_qsort(a, b, n) && sc_same_as_qsort(a, c, n) && sc_same_as_qsort(a, d, n));
    }

    /* worst case demo: PEHLE SE SORTED input par Lomuto -> n^2/2 comparisons */
    enum { N = 3000 };
    static int s[N];
    for (int i = 0; i < N; i++) s[i] = i;
    cmps = 0; quick_lomuto(s, 0, N - 1);
    printf("lomuto on sorted input  : %lld comparisons (n^2/2 = %d)\n", cmps, N * (N - 1) / 2);
    for (int i = 0; i < N; i++) s[i] = i;
    cmps = 0; quick_3way(s, 0, N - 1);
    printf("random-pivot on same    : %lld comparisons (~2n ln n = %.0f)\n", cmps, 2 * N * 8.0);
    for (int i = 0; i < N; i++) s[i] = 7;
    cmps = 0; quick_3way(s, 0, N - 1);
    printf("3-way on all-equal input: %lld comparisons (one pass)\n", cmps);
    return 0;
}
