/* Problem 03: power(x, n) for double x and ANY integer n (including negative and
 *             very large |n|) in O(log n) recursive calls.
 *   n < 0   -> 1 / power(x, -n)   (careful: -n overflows for LLONG_MIN, so
 *              we handle negative n by recursing on n / 2 which keeps the sign)
 *   half = power(x, n / 2); result = half * half * (extra factor if n is odd)
 */
#include <stdio.h>
#include <math.h>
#include <limits.h>
#include <assert.h>

static int calls;

double power(double x, long long n)
{
    calls++;
    if (n == 0) return 1.0;
    double half = power(x, n / 2);           /* n / 2 truncates toward 0, sign kept */
    double r = half * half;
    if (n % 2 == 1)  r *= x;                 /* positive odd */
    if (n % 2 == -1) r /= x;                 /* negative odd */
    return r;
}

int main(void)
{
    assert(power(2, 10) == 1024.0);
    assert(power(2, -2) == 0.25);
    assert(fabs(power(2.1, 3) - 9.261) < 1e-9);
    assert(power(1.0, LLONG_MIN) == 1.0);   /* no overflow trouble */
    calls = 0;
    power(1.0000001, 1000000000000LL);
    printf("calls for n = 10^12: %d\n", calls);
    assert(calls <= 42);
    for (int n = -30; n <= 30; n++) assert(fabs(power(1.5, n) - pow(1.5, n)) < 1e-9 * pow(1.5, n > 0 ? n : -n));
    printf("p03 OK\n");
    return 0;
}
