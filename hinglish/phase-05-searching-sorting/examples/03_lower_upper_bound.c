/*
 * 03_lower_upper_bound.c
 * ----------------------
 * Topic : Do sabse kaam ke binary searches. Ye kabhi "jaldi nahi rukte";
 *         ye ek SEEMA dhoondhte hain.
 *
 *   lower_bound(key) = a[i] >= key wala pehla index i   (na ho to n)
 *   upper_bound(key) = a[i] >  key wala pehla index i   (na ho to n)
 *
 *   a = [1 2 2 2 5 7], key = 2
 *        0 1 2 3 4 5
 *   lower_bound = 1, upper_bound = 4
 *   pehli ghatna = 1, aakhri ghatna = upper - 1 = 3, ginti = upper - lower = 3
 *
 * Half-open range [lo, hi): jawab hamesha isi mein hai; lo < hi tak loop.
 */

#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

int lower_bound(const int *a, int n, int key)
{
    int lo = 0, hi = n;                  /* jawab [lo, hi] mein ... hi = n matlab "koi nahi" */
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] < key) lo = mid + 1;  /* mid bahut chhota hai: jawab uske baad hai */
        else              hi = mid;      /* mid jawab ho sakta hai: use rakho */
    }
    return lo;
}

int upper_bound(const int *a, int n, int key)
{
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] <= key) lo = mid + 1; /* sirf antar: < ki jagah <= */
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
    assert(lower_bound(a, 6, 3) == 4 && upper_bound(a, 6, 3) == 4);   /* maujood nahi: ginti 0 */
    assert(lower_bound(a, 6, 0) == 0 && lower_bound(a, 6, 9) == 6);   /* kisi bhi sire se bahar */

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
