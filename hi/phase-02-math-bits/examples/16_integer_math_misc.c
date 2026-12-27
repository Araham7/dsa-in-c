/*
 * 16_integer_math_misc.c
 * ----------------------
 * विषय : हर जगह इस्तेमाल होने वाले छोटे पूर्णांक-गणित उपकरण।
 *   - बिना फ़्लोटिंग पॉइंट के ceiling भाग
 *   - सटीक पूर्णांक वर्गमूल (बड़े n के लिए फ़्लोटिंग sqrt 1 से ग़लत हो सकता है)
 *   - epsilon के साथ double की तुलना
 *   - ऋणात्मक के लिए rounding और floor
 */

#include <stdio.h>
#include <math.h>
#include <assert.h>

/* a >= 0, b > 0 के लिए ceil(a / b) */
long long ceil_div(long long a, long long b) { return (a + b - 1) / b; }

/* floor(sqrt(n)) सटीक, उत्तर पर binary search से: O(log n) */
long long isqrt(long long n)
{
    long long lo = 0, hi = 3037000499LL;          /* floor(sqrt(LLONG_MAX)) */
    if (hi > n) hi = n;
    while (lo < hi) {
        long long mid = lo + (hi - lo + 1) / 2;   /* ऊपरी mid ताकि लूप ख़त्म हो */
        if (mid <= n / mid) lo = mid;             /* mid*mid <= n, बिना ओवरफ़्लो के लिखा */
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

    /* पूर्णांक भाग शून्य की ओर काटता है: -7/2 = -3, पर floor(-3.5) = -4 */
    printf("-7 / 2 = %d, floor(-7/2.0) = %.0f\n", -7 / 2, floor(-7 / 2.0));
    return 0;
}
