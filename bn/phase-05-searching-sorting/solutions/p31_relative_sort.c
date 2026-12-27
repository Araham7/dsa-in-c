/* সমস্যা 31: Relative sort। arr1 এমনভাবে sort করো যাতে উপাদান arr2-এর দেওয়া
 *             ক্রম মানে (ভিন্ন মান); arr2-এ নেই এমন উপাদান শেষে ঊর্ধ্বক্রমে।
 *   arr1 [2,3,1,3,2,4,6,7,9,2,19], arr2 [2,1,4,3,9,6] -> 2 2 2 1 4 3 3 9 6 7 19
 * প্রতিটি মানকে rank দাও: arr2-এ তার index, না থাকলে (big + value)।
 * তারপর rank অনুযায়ী sort করো (মান 0..1000 -> rank টেবিল)।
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
    for (int v = 0; v <= 1000; v++) rank_of[v] = 2000 + v;     /* তালিকায় নেই: সবার পরে, ঊর্ধ্বক্রমে */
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
