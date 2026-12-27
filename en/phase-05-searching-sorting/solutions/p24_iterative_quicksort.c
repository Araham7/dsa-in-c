/* Problem 24: Quick sort WITHOUT recursion: an explicit stack of (lo, hi) ranges,
 *             median-of-three pivot, and insertion sort for small ranges.
 *   - push the LARGER part, process the smaller first -> stack depth O(log n)
 *   - median-of-three: pivot = median of a[lo], a[mid], a[hi] (defeats the
 *     sorted-input worst case)
 * Checked on random, sorted, reversed and all-equal inputs.
 */
#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

static void swap(int *x, int *y) { int t = *x; *x = *y; *y = t; }

static void small_insertion(int *a, int lo, int hi)
{
    for (int i = lo + 1; i <= hi; i++) { int k = a[i], j = i - 1; while (j >= lo && a[j] > k) { a[j + 1] = a[j]; j--; } a[j + 1] = k; }
}

static int max_depth;

void quick_iter(int *a, int n)
{
    if (n < 2) return;
    int stack[128][2], top = 0;               /* 2 * log2(n) ranges is plenty */
    stack[top][0] = 0; stack[top][1] = n - 1; top++;
    while (top) {
        top--;
        int lo = stack[top][0], hi = stack[top][1];
        while (hi - lo > 16) {
            int mid = lo + (hi - lo) / 2;      /* median of three -> a[mid] */
            if (a[mid] < a[lo]) swap(&a[mid], &a[lo]);
            if (a[hi] < a[lo]) swap(&a[hi], &a[lo]);
            if (a[hi] < a[mid]) swap(&a[hi], &a[mid]);
            int pivot = a[mid], i = lo, j = hi;
            while (i <= j) {                   /* Hoare-style partition */
                while (a[i] < pivot) i++;
                while (a[j] > pivot) j--;
                if (i <= j) swap(&a[i++], &a[j--]);
            }
            /* now [lo..j] <= pivot <= [i..hi]; push the larger, loop on the smaller */
            if (j - lo > hi - i) { stack[top][0] = lo; stack[top][1] = j; top++; lo = i; }
            else                 { stack[top][0] = i; stack[top][1] = hi; top++; hi = j; }
            if (top > max_depth) max_depth = top;
        }
        small_insertion(a, lo, hi);
    }
}

int main(void)
{
    int n = 200000;
    int *a = malloc(n * sizeof *a), *b = malloc(n * sizeof *b);
    if (!a || !b) return 1;
    for (int kind = 0; kind < 4; kind++) {
        for (int i = 0; i < n; i++)
            a[i] = b[i] = kind == 0 ? sc_rand(-1000000, 1000000) : kind == 1 ? i : kind == 2 ? n - i : 42;
        quick_iter(b, n);
        assert(sc_same_as_qsort(a, b, n));
    }
    printf("max explicit stack depth used: %d\n", max_depth);
    assert(max_depth < 40);
    for (int t = 0; t < 300; t++) {
        int m = sc_rand(0, 100);
        for (int i = 0; i < m; i++) a[i] = b[i] = sc_rand(0, 5);
        quick_iter(b, m);
        assert(sc_same_as_qsort(a, b, m));
    }
    free(a); free(b);
    printf("p24 OK\n");
    return 0;
}
