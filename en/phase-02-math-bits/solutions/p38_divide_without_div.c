/* Problem 38: Divide two ints without *, / or %. Truncate toward zero.
 *             Clamp INT_MIN / -1 to INT_MAX.
 * Long division in binary: for bit k from 31 down to 0, if (divisor << k) fits
 * into the remaining dividend, subtract it and set bit k of the quotient.
 * Work with non-negative 64-bit values to avoid overflow on INT_MIN.  O(32)
 */
#include <stdio.h>
#include <limits.h>
#include <assert.h>

int divide(int dividend, int divisor)
{
    if (dividend == INT_MIN && divisor == -1) return INT_MAX;
    int negative = (dividend < 0) != (divisor < 0);
    long long a = dividend < 0 ? -(long long)dividend : dividend;
    long long b = divisor  < 0 ? -(long long)divisor  : divisor;
    long long q = 0;
    for (int k = 31; k >= 0; k--) {
        if ((b << k) <= a) {               /* b * 2^k fits */
            a -= b << k;
            q |= 1LL << k;
        }
    }
    return (int)(negative ? -q : q);
}

int main(void)
{
    assert(divide(10, 3) == 3);
    assert(divide(7, -3) == -2);
    assert(divide(-7, 2) == -3);
    assert(divide(0, 5) == 0);
    assert(divide(INT_MIN, -1) == INT_MAX);
    assert(divide(INT_MIN, 1) == INT_MIN);
    assert(divide(INT_MAX, 2) == INT_MAX / 2);
    for (int a = -1000; a <= 1000; a += 13)
        for (int b = -50; b <= 50; b++)
            if (b) assert(divide(a, b) == a / b);
    printf("p38 OK\n");
    return 0;
}
