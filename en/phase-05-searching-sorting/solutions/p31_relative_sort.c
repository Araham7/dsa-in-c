/* Problem 31: Relative sort. Sort arr1 so its elements follow the ORDER given by
 *             arr2 (distinct values); elements not in arr2 go at the end ascending.
 *   arr1 [2,3,1,3,2,4,6,7,9,2,19], arr2 [2,1,4,3,9,6] -> 2 2 2 1 4 3 3 9 6 7 19
 * Give each value a rank: its index in arr2, or (big + value) if absent.
 * Then sort by rank (values 0..1000 -> rank table).
 */
#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

static int rank_of[1001];
static int by_rank(const void *x, const void *y)
{
    int a = rank_of[*(const int *)x], b = rank_of[*(const int *)y];
    return (a > b) - (a < b);
}

void relative_sort(int *a1, int n1, const int *a2, int n2)
{
    for (int v = 0; v <= 1000; v++) rank_of[v] = 2000 + v;     /* not listed: after all, ascending */
    for (int i = 0; i < n2; i++) rank_of[a2[i]] = i;
    qsort(a1, n1, sizeof *a1, by_rank);
}

int main(void)
{
    int a1[] = {2, 3, 1, 3, 2, 4, 6, 7, 9, 2, 19}, a2[] = {2, 1, 4, 3, 9, 6};
    relative_sort(a1, 11, a2, 6);
    int e[] = {2, 2, 2, 1, 4, 3, 3, 9, 6, 7, 19};
    for (int i = 0; i < 11; i++) assert(a1[i] == e[i]);
    printf("p31 OK\n");
    return 0;
}
