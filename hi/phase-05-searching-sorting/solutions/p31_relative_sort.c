/* प्रश्न 31: Relative sort। arr1 को ऐसे sort करें कि उसके तत्व arr2 के दिए
 *             क्रम का पालन करें (अलग मान); arr2 में न होने वाले अंत में बढ़ते क्रम में।
 *   arr1 [2,3,1,3,2,4,6,7,9,2,19], arr2 [2,1,4,3,9,6] -> 2 2 2 1 4 3 3 9 6 7 19
 * हर मान को rank दें: arr2 में उसका index, या न हो तो (big + value)।
 * फिर rank से sort करें (मान 0..1000 -> rank तालिका)।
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
    for (int v = 0; v <= 1000; v++) rank_of[v] = 2000 + v;     /* सूची में नहीं: सबके बाद, बढ़ते क्रम में */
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
