/*
 * 11_merge_intervals.c
 * --------------------
 * विषय : Sorting पूर्व-चरण के रूप में। Overlap करने वाले intervals merge करें।
 *
 *   [1,3] [8,10] [2,6] [15,18]
 *   start से sort  -> [1,3] [2,6] [8,10] [15,18]
 *   scan: [1,3] & [2,6] overlap (2 <= 3) -> [1,6]
 *         [8,10] 6 के बाद शुरू -> नया interval
 *   परिणाम: [1,6] [8,10] [15,18]
 *
 * Sort के बाद, एक interval सिर्फ़ आख़िरी merged वाले से overlap कर सकता है।
 * Sort के लिए O(n log n) + scan के लिए O(n)।
 */

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

typedef struct { int start, end; } Interval;

static int by_start(const void *x, const void *y)
{
    const Interval *a = x, *b = y;
    return (a->start > b->start) - (a->start < b->start);
}

int merge_intervals(Interval *v, int n)    /* in place merge करता है, नई गिनती लौटाता है */
{
    if (n == 0) return 0;
    qsort(v, n, sizeof v[0], by_start);
    int k = 0;                              /* v[0..k] = अब तक merged */
    for (int i = 1; i < n; i++) {
        if (v[i].start <= v[k].end) {       /* आख़िरी merged interval से overlap करता है */
            if (v[i].end > v[k].end) v[k].end = v[i].end;
        } else {
            v[++k] = v[i];                  /* नया merged interval शुरू करें */
        }
    }
    return k + 1;
}

int main(void)
{
    Interval v[] = { {1, 3}, {8, 10}, {2, 6}, {15, 18} };
    int k = merge_intervals(v, 4);
    for (int i = 0; i < k; i++) printf("[%d,%d] ", v[i].start, v[i].end);
    printf("\n");
    assert(k == 3 && v[0].end == 6 && v[1].start == 8);

    Interval w[] = { {1, 4}, {4, 5}, {2, 3} };
    k = merge_intervals(w, 3);
    assert(k == 1 && w[0].start == 1 && w[0].end == 5);   /* छूना भी overlap माना जाता है */
    return 0;
}
