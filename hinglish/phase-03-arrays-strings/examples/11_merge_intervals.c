/*
 * 11_merge_intervals.c
 * --------------------
 * Topic : Sorting pehle ke step ke roop mein. Overlap karne wale intervals merge karo.
 *
 *   [1,3] [8,10] [2,6] [15,18]
 *   start se sort  -> [1,3] [2,6] [8,10] [15,18]
 *   scan: [1,3] & [2,6] overlap (2 <= 3) -> [1,6]
 *         [8,10] 6 ke baad shuru -> naya interval
 *   result: [1,6] [8,10] [15,18]
 *
 * Sort ke baad, ek interval sirf AAKHRI merged wale se overlap kar sakta hai.
 * Sort ke liye O(n log n) + scan ke liye O(n).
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

int merge_intervals(Interval *v, int n)    /* in place merge karta hai, nayi ginti return karta hai */
{
    if (n == 0) return 0;
    qsort(v, n, sizeof v[0], by_start);
    int k = 0;                              /* v[0..k] = ab tak merged */
    for (int i = 1; i < n; i++) {
        if (v[i].start <= v[k].end) {       /* aakhri merged interval se overlap karta hai */
            if (v[i].end > v[k].end) v[k].end = v[i].end;
        } else {
            v[++k] = v[i];                  /* naya merged interval shuru karo */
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
    assert(k == 1 && w[0].start == 1 && w[0].end == 5);   /* chhoona bhi overlap mana jaata hai */
    return 0;
}
