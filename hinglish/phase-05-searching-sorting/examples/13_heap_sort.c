/*
 * 13_heap_sort.c
 * --------------
 * Topic : Heap sort. (Heaps Phase 9 mein gehraai se.)
 *
 * MAX-HEAP ek array hai jise complete binary tree maana jaata hai jahan har parent
 * apne bachchon se >= hai: i ke bachche 2i+1 aur 2i+2 hain. Maximum a[0] par hai.
 *   1. array se max-heap banao (aakhri parent se upar tak sift down)  O(n)
 *   2. dohrao: a[0] (max) ko aakhri element se swap, heap chhota karo,
 *      naye root ko sift down                                            har ek O(log n)
 * Kul O(n log n) HAMESHA, in place, O(1) extra memory, stable NAHI.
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
        if (largest == i) return;                 /* heap property sahi hai */
        int t = a[i]; a[i] = a[largest]; a[largest] = t;
        i = largest;                              /* neeche jaari rakho */
    }
}

void heap_sort(int *a, int n)
{
    for (int i = n / 2 - 1; i >= 0; i--) sift_down(a, n, i);    /* heap banao */
    for (int end = n - 1; end > 0; end--) {
        int t = a[0]; a[0] = a[end]; a[end] = t;               /* max aakhir mein jaata hai */
        sift_down(a, end, 0);                                   /* chhota heap theek karo */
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
