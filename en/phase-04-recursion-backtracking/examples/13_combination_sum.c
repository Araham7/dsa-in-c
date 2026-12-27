/*
 * 13_combination_sum.c
 * --------------------
 * Topic : Backtracking with a running TARGET and pruning.
 *
 * Distinct candidates, each may be used UNLIMITED times. Find all combinations
 * summing to target.  [2,3,6,7], target 7 -> [2,2,3] [7]
 *
 *   try candidate c[i] (i >= start, so combinations stay in non-decreasing order):
 *     if c[i] > remaining -> stop (candidates are SORTED, larger ones fail too)
 *     choose c[i], recurse with SAME i (reuse allowed), un-choose
 */

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

static int found;

static int cmp(const void *x, const void *y) { return *(const int *)x - *(const int *)y; }

void comb_sum(const int *c, int n, int start, int remaining, int *cur, int size)
{
    if (remaining == 0) {
        printf("[");
        for (int i = 0; i < size; i++) printf(i ? ",%d" : "%d", cur[i]);
        printf("] ");
        found++;
        return;
    }
    for (int i = start; i < n; i++) {
        if (c[i] > remaining) break;                    /* prune: sorted */
        cur[size] = c[i];                               /* choose */
        comb_sum(c, n, i, remaining - c[i], cur, size + 1);   /* i, not i+1: reuse */
    }                                                   /* un-choose = size not increased */
}

int main(void)
{
    int c[] = {7, 3, 2, 6}, cur[64];
    qsort(c, 4, sizeof(int), cmp);
    comb_sum(c, 4, 0, 7, cur, 0);
    printf("\n");
    assert(found == 2);

    int d[] = {2, 3, 5};
    found = 0;
    comb_sum(d, 3, 0, 8, cur, 0);     /* [2,2,2,2] [2,3,3] [3,5] */
    printf("\n");
    assert(found == 3);
    return 0;
}
