/* Problem 31: Relative sort. arr1 ko aise sort karo ki uske elements arr2 ke diye
 *             KRAM ka paalan karein (alag values); arr2 mein na hone wale aakhir mein badhte kram mein.
 *   arr1 [2,3,1,3,2,4,6,7,9,2,19], arr2 [2,1,4,3,9,6] -> 2 2 2 1 4 3 3 9 6 7 19
 * Har value ko rank do: arr2 mein uska index, ya na ho to (big + value).
 * Phir rank se sort karo (values 0..1000 -> rank table).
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
    for (int v = 0; v <= 1000; v++) rank_of[v] = 2000 + v;     /* list mein nahi: sabke baad, badhte kram mein */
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
