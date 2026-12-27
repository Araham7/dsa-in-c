/* Problem 05: Maximum PRODUCT of a contiguous subarray (integers, may be negative or 0).
 *   [2, 3, -2, 4] -> 6;   [-2, 0, -1] -> 0;   [-2, 3, -4] -> 24
 * Kadane's idea needs TWO values: the max AND the min product ending at i, because
 * multiplying by a negative number turns the smallest into the largest.
 *   hi' = max(x, hi * x, lo * x)    lo' = min(x, hi * x, lo * x)
 * Checked against O(n^2).
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

long long max_product(const int *a, int n)
{
    long long hi = a[0], lo = a[0], best = a[0];
    for (int i = 1; i < n; i++) {
        long long x = a[i], p = hi * x, q = lo * x;
        long long nh = x, nl = x;
        if (p > nh) nh = p;
        if (q > nh) nh = q;
        if (p < nl) nl = p;
        if (q < nl) nl = q;
        hi = nh; lo = nl;
        if (hi > best) best = hi;
    }
    return best;
}

int main(void)
{
    int a[] = {2, 3, -2, 4}, b[] = {-2, 0, -1}, c[] = {-2, 3, -4};
    assert(max_product(a, 4) == 6 && max_product(b, 3) == 0 && max_product(c, 3) == 24);
    int x[30];
    for (int it = 0; it < 20000; it++) {
        int n = rnd(1, 25);
        for (int i = 0; i < n; i++) x[i] = rnd(-4, 4);
        long long best = x[0];
        for (int i = 0; i < n; i++) { long long p = 1; for (int j = i; j < n; j++) { p *= x[j]; if (p > best) best = p; } }
        assert(max_product(x, n) == best);
    }
    printf("p05 OK\n");
    return 0;
}
