/*
 * 11_merge_intervals.c
 * --------------------
 * Topic : Sorting as a preprocessing step. Merge overlapping intervals.
 *
 *   [1,3] [8,10] [2,6] [15,18]
 *   sort by start  -> [1,3] [2,6] [8,10] [15,18]
 *   scan: [1,3] & [2,6] overlap (2 <= 3) -> [1,6]
 *         [8,10] starts after 6 -> new interval
 *   result: [1,6] [8,10] [15,18]
 *
 * After sorting, an interval can only overlap the LAST merged one.
 * O(n log n) for the sort + O(n) for the scan.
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

int merge_intervals(Interval *v, int n)    /* merges in place, returns new count */
{
    if (n == 0) return 0;
    qsort(v, n, sizeof v[0], by_start);
    int k = 0;                              /* v[0..k] = merged so far */
    for (int i = 1; i < n; i++) {
        if (v[i].start <= v[k].end) {       /* overlaps the last merged interval */
            if (v[i].end > v[k].end) v[k].end = v[i].end;
        } else {
            v[++k] = v[i];                  /* start a new merged interval */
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
    assert(k == 1 && w[0].start == 1 && w[0].end == 5);   /* touching counts as overlap */
    return 0;
}
