/*
 * 16_integer_math_misc.c
 * ----------------------
 * বিষয় : সর্বত্র ব্যবহৃত ছোট পূর্ণসংখ্যা-গণিত হাতিয়ার।
 *   - ফ্লোটিং পয়েন্ট ছাড়া ceiling ভাগ
 *   - সঠিক পূর্ণসংখ্যা বর্গমূল (বড় n-এ ফ্লোটিং sqrt 1 ভুল হতে পারে)
 *   - epsilon দিয়ে double তুলনা
 *   - ঋণাত্মকে rounding আর floor
 */

#include <stdio.h>
#include <math.h>
#include <assert.h>

/* a >= 0, b > 0-এ ceil(a / b) */
long long ceil_div(long long a, long long b) { return (a + b - 1) / b; }

/* floor(sqrt(n)) নিখুঁতভাবে, উত্তরের ওপর binary search দিয়ে: O(log n) */
long long isqrt(long long n)
{
    long long lo = 0, hi = 3037000499LL;          /* floor(sqrt(LLONG_MAX)) */
    if (hi > n) hi = n;
    while (lo < hi) {
        long long mid = lo + (hi - lo + 1) / 2;   /* ওপরের mid যাতে লুপ শেষ হয় */
        if (mid <= n / mid) lo = mid;             /* mid*mid <= n, ওভারফ্লো ছাড়া লেখা */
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

    /* পূর্ণসংখ্যা ভাগ শূন্যের দিকে কাটে: -7/2 = -3, কিন্তু floor(-3.5) = -4 */
    printf("-7 / 2 = %d, floor(-7/2.0) = %.0f\n", -7 / 2, floor(-7 / 2.0));
    return 0;
}
