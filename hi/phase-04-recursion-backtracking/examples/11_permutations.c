/*
 * 11_permutations.c
 * -----------------
 * विषय : n अलग वस्तुओं के सभी क्रम (n!)। दो प्रसिद्ध तरीके।
 *
 * तरीका 1 - used[] ऐरे:
 *   स्थान 'pos' को किसी भी न इस्तेमाल हुई वस्तु से भरें; used चिह्नित करें, recurse, UNMARK।
 * तरीका 2 - swapping:
 *   i in pos..n-1 के लिए: swap(a[pos], a[i]); recurse(pos + 1); वापस swap।
 *   ('pos' से पहले के स्थान तय हैं; a[pos..n-1] बचे विकल्प हैं)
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
        used[i] = 1; cur[pos] = a[i];        /* चुनें   */
        perm_used(a, n, cur, pos + 1, used); /* explore  */
        used[i] = 0;                         /* un-choose */
    }
}

static void swap(int *x, int *y) { int t = *x; *x = *y; *y = t; }

int perm_swap(int *a, int n, int pos)        /* क्रमचयों की संख्या लौटाता है */
{
    if (pos == n) return 1;
    int total = 0;
    for (int i = pos; i < n; i++) {
        swap(&a[pos], &a[i]);                /* इस स्थान के लिए a[i] चुनें */
        total += perm_swap(a, n, pos + 1);
        swap(&a[pos], &a[i]);                /* पूर्ववत: ऐरे वापस करें */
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
    for (int i = 0; i < 7; i++) assert(b[i] == i + 1);   /* un-swaps से ऐरे वापस आ गया */
    printf("7 items: %d permutations, array restored\n", 5040);
    return 0;
}
