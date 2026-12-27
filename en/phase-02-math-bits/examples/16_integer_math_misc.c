/*
 * 16_integer_math_misc.c
 * ----------------------
 * Topic : Small integer-math tools used everywhere.
 *   - ceiling division without floating point
 *   - exact integer square root (floating sqrt can be off by one for big n)
 *   - comparing doubles with an epsilon
 *   - rounding and floor for negatives
 */

#include <stdio.h>
#include <math.h>
#include <assert.h>

/* ceil(a / b) for a >= 0, b > 0 */
long long ceil_div(long long a, long long b) { return (a + b - 1) / b; }

/* floor(sqrt(n)) exactly, by binary search on the answer: O(log n) */
long long isqrt(long long n)
{
    long long lo = 0, hi = 3037000499LL;          /* floor(sqrt(LLONG_MAX)) */
    if (hi > n) hi = n;
    while (lo < hi) {
        long long mid = lo + (hi - lo + 1) / 2;   /* upper mid so the loop ends */
        if (mid <= n / mid) lo = mid;             /* mid*mid <= n, written without overflow */
        else hi = mid - 1;
    }
    return lo;
}

int nearly_equal(double a, double b) { return fabs(a - b) < 1e-9; }

int main(void)
{
    printf("ceil(7/2) = %lld, ceil(8/2) = %lld\n", ceil_div(7, 2), ceil_div(8, 2));

    long long big = 999999999999999999LL;
    printf("isqrt(%lld) = %lld\n", big, isqrt(big));
    long long r = isqrt(big);
    assert(r * r <= big && (r + 1) > big / (r + 1));
    for (long long n = 0; n < 100000; n++) {
        long long s = isqrt(n);
        assert(s * s <= n && (s + 1) * (s + 1) > n);
    }

    double x = 0.1 + 0.2;
    printf("0.1 + 0.2 == 0.3 ? %s   nearly_equal ? %s\n",
           x == 0.3 ? "yes" : "NO", nearly_equal(x, 0.3) ? "yes" : "no");
    printf("0.1 + 0.2 = %.17f\n", x);

    /* Integer division truncates toward zero: -7/2 = -3, but floor(-3.5) = -4 */
    printf("-7 / 2 = %d, floor(-7/2.0) = %.0f\n", -7 / 2, floor(-7 / 2.0));
    return 0;
}
