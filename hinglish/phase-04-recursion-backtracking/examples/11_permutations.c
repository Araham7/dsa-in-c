/*
 * 11_permutations.c
 * -----------------
 * Topic : n alag items ke saare kram (n!). Do classic tareeke.
 *
 * Tareeka 1 - used[] array:
 *   position 'pos' ko kisi bhi na use kiye item se bharo; used mark karo, recurse, UNMARK.
 * Tareeka 2 - swapping:
 *   i in pos..n-1 ke liye: swap(a[pos], a[i]); recurse(pos + 1); wapas swap.
 *   ('pos' se pehle ki positions fixed hain; a[pos..n-1] bache vikalp hain)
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
        used[i] = 1; cur[pos] = a[i];        /* chuno   */
        perm_used(a, n, cur, pos + 1, used); /* explore  */
        used[i] = 0;                         /* un-choose */
    }
}

static void swap(int *x, int *y) { int t = *x; *x = *y; *y = t; }

int perm_swap(int *a, int n, int pos)        /* permutations ki sankhya return karta hai */
{
    if (pos == n) return 1;
    int total = 0;
    for (int i = pos; i < n; i++) {
        swap(&a[pos], &a[i]);                /* is position ke liye a[i] chuno */
        total += perm_swap(a, n, pos + 1);
        swap(&a[pos], &a[i]);                /* undo: array wapas karo */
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
    for (int i = 0; i < 7; i++) assert(b[i] == i + 1);   /* un-swaps se array wapas aa gaya */
    printf("7 items: %d permutations, array restored\n", 5040);
    return 0;
}
