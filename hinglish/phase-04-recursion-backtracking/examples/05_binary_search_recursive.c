/*
 * 05_binary_search_recursive.c
 * ----------------------------
 * Topic : Problem ko aadha karne wala recursion: T(n) = T(n/2) + O(1) -> O(log n).
 *
 *   search(lo, hi): mid dekho
 *     a[mid] == key -> mil gaya
 *     a[mid] <  key -> search(mid + 1, hi)    (right aadha)
 *     a[mid] >  key -> search(lo, mid - 1)    (left aadha)
 *     lo > hi       -> nahi mila              (base case: khaali range)
 */

#include <stdio.h>
#include <assert.h>

int bsearch_rec(const int *a, int lo, int hi, int key)
{
    if (lo > hi) return -1;                        /* khaali range */
    int mid = lo + (hi - lo) / 2;
    if (a[mid] == key) return mid;
    if (a[mid] < key) return bsearch_rec(a, mid + 1, hi, key);
    return bsearch_rec(a, lo, mid - 1, key);
}

int main(void)
{
    int a[] = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};
    for (int i = 0; i < 10; i++) assert(bsearch_rec(a, 0, 9, a[i]) == i);
    assert(bsearch_rec(a, 0, 9, 7) == -1);
    printf("index of 23 = %d\n", bsearch_rec(a, 0, 9, 23));
    return 0;
}
