/*
 * 11_permutations.c
 * -----------------
 * বিষয় : n-টি ভিন্ন বস্তুর সব ক্রম (n!)। দুটি চিরাচরিত পদ্ধতি।
 *
 * পদ্ধতি 1 - used[] অ্যারে:
 *   অবস্থান 'pos' অব্যবহৃত যেকোনো বস্তু দিয়ে ভরো; used চিহ্নিত, recurse, UNMARK।
 * পদ্ধতি 2 - swapping:
 *   i in pos..n-1-এ: swap(a[pos], a[i]); recurse(pos + 1); আবার swap।
 *   ('pos'-এর আগের অবস্থান স্থির; a[pos..n-1] বাকি বিকল্প)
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
        used[i] = 1; cur[pos] = a[i];        /* বাছো   */
        perm_used(a, n, cur, pos + 1, used); /* explore  */
        used[i] = 0;                         /* un-choose */
    }
}

static void swap(int *x, int *y) { int t = *x; *x = *y; *y = t; }

int perm_swap(int *a, int n, int pos)        /* বিন্যাসের সংখ্যা ফেরত দেয় */
{
    if (pos == n) return 1;
    int total = 0;
    for (int i = pos; i < n; i++) {
        swap(&a[pos], &a[i]);                /* এই অবস্থানে a[i] বাছো */
        total += perm_swap(a, n, pos + 1);
        swap(&a[pos], &a[i]);                /* ফেরানো: অ্যারে ফিরিয়ে দাও */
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
    for (int i = 0; i < 7; i++) assert(b[i] == i + 1);   /* un-swap-এ অ্যারে ফিরে এসেছে */
    printf("7 items: %d permutations, array restored\n", 5040);
    return 0;
}
