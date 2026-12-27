/*
 * 13_heap_sort.c
 * --------------
 * विषय : Heap sort। (Heaps Phase 9 में गहराई से।)
 *
 * MAX-HEAP एक ऐरे है जिसे complete binary tree माना जाता है जहाँ हर parent
 * अपने बच्चों से >= है: i के बच्चे 2i+1 और 2i+2 हैं। अधिकतम a[0] पर है।
 *   1. ऐरे से max-heap बनाएँ (आख़िरी parent से ऊपर तक sift down)  O(n)
 *   2. दोहराएँ: a[0] (max) को आख़िरी तत्व से स्वैप, heap छोटा करें,
 *      नए root को sift down                                             हर एक O(log n)
 * कुल O(n log n) हमेशा, in place, O(1) अतिरिक्त मेमोरी, stable नहीं।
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
        if (largest == i) return;                 /* heap गुण सही है */
        int t = a[i]; a[i] = a[largest]; a[largest] = t;
        i = largest;                              /* नीचे जारी रखें */
    }
}

void heap_sort(int *a, int n)
{
    for (int i = n / 2 - 1; i >= 0; i--) sift_down(a, n, i);    /* heap बनाएँ */
    for (int end = n - 1; end > 0; end--) {
        int t = a[0]; a[0] = a[end]; a[end] = t;               /* max अंत में जाता है */
        sift_down(a, end, 0);                                   /* छोटा heap ठीक करें */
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
