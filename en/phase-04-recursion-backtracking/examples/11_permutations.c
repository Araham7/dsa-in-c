/*
 * 11_permutations.c
 * -----------------
 * Topic : All orderings (n!) of n distinct items. Two classic methods.
 *
 * Method 1 - used[] array:
 *   fill position 'pos' with any item not used yet; mark used, recurse, UNMARK.
 * Method 2 - swapping:
 *   for i in pos..n-1: swap(a[pos], a[i]); recurse(pos + 1); swap back.
 *   (positions before 'pos' are fixed; a[pos..n-1] are the remaining choices)
 *
 * BACKTRACKING template:   choose  ->  explore (recurse)  ->  un-choose
 */

#include <stdio.h>
#include <assert.h>

static int printed;

void perm_used(const int *a, int n, int *cur, int pos, int *used)
{
    if (pos == n) {
        for (int i = 0; i < n; i++) printf("%d", cur[i]);
        printf(" ");
        printed++;
        return;
    }
    for (int i = 0; i < n; i++) {
        if (used[i]) continue;
        used[i] = 1; cur[pos] = a[i];        /* choose   */
        perm_used(a, n, cur, pos + 1, used); /* explore  */
        used[i] = 0;                         /* un-choose */
    }
}

static void swap(int *x, int *y) { int t = *x; *x = *y; *y = t; }

int perm_swap(int *a, int n, int pos)        /* returns the number of permutations */
{
    if (pos == n) return 1;
    int total = 0;
    for (int i = pos; i < n; i++) {
        swap(&a[pos], &a[i]);                /* choose a[i] for this position */
        total += perm_swap(a, n, pos + 1);
        swap(&a[pos], &a[i]);                /* undo: restore the array */
    }
    return total;
}

int main(void)
{
    int a[] = {1, 2, 3}, cur[3], used[3] = {0};
    printf("used[] method: ");
    perm_used(a, 3, cur, 0, used);
    printf("\n");
    assert(printed == 6);

    int b[] = {1, 2, 3, 4, 5, 6, 7};
    assert(perm_swap(b, 7, 0) == 5040);      /* 7! */
    for (int i = 0; i < 7; i++) assert(b[i] == i + 1);   /* array restored by the un-swaps */
    printf("7 items: %d permutations, array restored\n", 5040);
    return 0;
}
