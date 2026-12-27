/*
 * 13_heap_sort.c
 * --------------
 * Topic : Heap sort. (Heaps are covered in depth in Phase 9.)
 *
 * A MAX-HEAP is an array viewed as a complete binary tree where every parent is
 * >= its children: children of i are 2i+1 and 2i+2. The maximum is at a[0].
 *   1. build a max-heap from the array (sift down from the last parent up)  O(n)
 *   2. repeat: swap a[0] (the max) with the last element, shrink the heap,
 *      sift the new root down                                              O(log n) each
 * Total O(n log n) ALWAYS, in place, O(1) extra memory, NOT stable.
 */

#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

static void sift_down(int *a, int n, int i)
{
    for (;;) {
        int largest = i, l = 2 * i + 1, r = 2 * i + 2;
        if (l < n && a[l] > a[largest]) largest = l;
        if (r < n && a[r] > a[largest]) largest = r;
        if (largest == i) return;                 /* heap property holds */
        int t = a[i]; a[i] = a[largest]; a[largest] = t;
        i = largest;                              /* continue down */
    }
}

void heap_sort(int *a, int n)
{
    for (int i = n / 2 - 1; i >= 0; i--) sift_down(a, n, i);    /* build heap */
    for (int end = n - 1; end > 0; end--) {
        int t = a[0]; a[0] = a[end]; a[end] = t;               /* max goes to the end */
        sift_down(a, end, 0);                                   /* fix the smaller heap */
    }
}

int main(void)
{
    int demo[] = {4, 10, 3, 5, 1};
    heap_sort(demo, 5);
    for (int i = 0; i < 5; i++) printf("%d ", demo[i]);
    printf("\n");
    for (int t = 0; t < 300; t++) {
        int n = sc_rand(0, 2000), a[2000], b[2000];
        for (int i = 0; i < n; i++) a[i] = b[i] = sc_rand(-1000, 1000);
        heap_sort(b, n);
        assert(sc_same_as_qsort(a, b, n));
    }
    return 0;
}
