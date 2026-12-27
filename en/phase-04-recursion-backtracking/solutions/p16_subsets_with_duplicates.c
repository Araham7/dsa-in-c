/* Problem 16: Subsets of an array that MAY contain duplicates, without repeating
 *             any subset.  [1,2,2] -> [] [1] [1,2] [1,2,2] [2] [2,2]
 * Sort, then use the "choose the next element" form of the recursion and skip
 * a value equal to its left neighbour AT THE SAME LEVEL (i > start).
 * Every node of this recursion is itself a subset (record on entry).
 * Count check: product over distinct values of (multiplicity + 1).
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "common_rand.h"

static int count;
static int cmp(const void *x, const void *y) { return *(const int *)x - *(const int *)y; }

void gen(const int *a, int n, int start, int *cur, int k, int print)
{
    if (print) { printf("["); for (int i = 0; i < k; i++) printf(i ? ",%d" : "%d", cur[i]); printf("] "); }
    count++;                                         /* every node is a subset */
    for (int i = start; i < n; i++) {
        if (i > start && a[i] == a[i - 1]) continue;  /* skip duplicate siblings */
        cur[k] = a[i];
        gen(a, n, i + 1, cur, k + 1, print);
    }
}

int main(void)
{
    int a[] = {2, 1, 2}, cur[20];
    qsort(a, 3, sizeof(int), cmp);
    gen(a, 3, 0, cur, 0, 1);
    printf("\n");
    assert(count == 6);

    int r[14];
    for (int t = 0; t < 200; t++) {
        int n = rnd_range(0, 14), mult[5] = {0};
        for (int i = 0; i < n; i++) { r[i] = rnd_range(0, 4); mult[r[i]]++; }
        qsort(r, n, sizeof(int), cmp);
        int want = 1;
        for (int v = 0; v < 5; v++) want *= mult[v] + 1;
        count = 0;
        gen(r, n, 0, cur, 0, 0);
        assert(count == want);
    }
    printf("p16 OK\n");
    return 0;
}
