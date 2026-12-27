/*
 * 13_combination_sum.c
 * --------------------
 * Topic : Chalte TARGET aur pruning ke saath backtracking.
 *
 * Alag candidates, har ek ASIMIT baar use ho sakta hai. Target jod wale saare
 * combinations dhoondho.  [2,3,6,7], target 7 -> [2,2,3] [7]
 *
 *   candidate c[i] try karo (i >= start, taaki combinations non-decreasing kram mein rahein):
 *     agar c[i] > remaining -> ruko (candidates SORTED hain, bade bhi fail honge)
 *     c[i] chuno, SAME i ke saath recurse (dobara use allowed), un-choose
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
        cur[size] = c[i];                               /* chuno */
        comb_sum(c, n, i, remaining - c[i], cur, size + 1);   /* i, i+1 nahi: dobara use */
    }                                                   /* un-choose = size nahi badha */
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
