/*
 * 03_lower_upper_bound.c
 * ----------------------
 * Topic : The two most useful binary searches. They never "stop early";
 *         they find a BOUNDARY.
 *
 *   lower_bound(key) = first index i with a[i] >= key   (n if none)
 *   upper_bound(key) = first index i with a[i] >  key   (n if none)
 *
 *   a = [1 2 2 2 5 7], key = 2
 *        0 1 2 3 4 5
 *   lower_bound = 1, upper_bound = 4
 *   first occurrence = 1, last occurrence = upper - 1 = 3, count = upper - lower = 3
 *
 * Half-open range [lo, hi): answer is always in it; loop while lo < hi.
 */

#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

int lower_bound(const int *a, int n, int key)
{
    int lo = 0, hi = n;                  /* answer in [lo, hi] ... hi = n means "none" */
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] < key) lo = mid + 1;  /* mid is too small: answer is after it */
        else              hi = mid;      /* mid could be the answer: keep it */
    }
    return lo;
}

int upper_bound(const int *a, int n, int key)
{
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] <= key) lo = mid + 1; /* only difference: <= instead of < */
        else               hi = mid;
    }
    return lo;
}

int main(void)
{
    int a[] = {1, 2, 2, 2, 5, 7};
    int lb = lower_bound(a, 6, 2), ub = upper_bound(a, 6, 2);
    printf("key 2: lower=%d upper=%d first=%d last=%d count=%d\n", lb, ub, lb, ub - 1, ub - lb);
    assert(lb == 1 && ub == 4);
    assert(lower_bound(a, 6, 3) == 4 && upper_bound(a, 6, 3) == 4);   /* absent: count 0 */
    assert(lower_bound(a, 6, 0) == 0 && lower_bound(a, 6, 9) == 6);   /* off either end */

    /* brute force check */
    int b[200];
    unsigned s = 7;
    for (int i = 0; i < 200; i++) { s = s * 1103515245u + 12345u; b[i] = (int)(s >> 20) % 30; }
    for (int i = 1; i < 200; i++) for (int j = i; j > 0 && b[j - 1] > b[j]; j--) { int t = b[j]; b[j] = b[j - 1]; b[j - 1] = t; }
    for (int key = -2; key < 33; key++) {
        int l = 0; while (l < 200 && b[l] < key) l++;
        int u = 0; while (u < 200 && b[u] <= key) u++;
        assert(lower_bound(b, 200, key) == l && upper_bound(b, 200, key) == u);
    }
    return 0;
}
