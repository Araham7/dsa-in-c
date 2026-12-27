/* Problem 01: Count the digits of an integer (including 0 and negatives)
 *             (a) with a loop, (b) with log10, and explain why (b) is risky.
 * Loop: O(number of digits) = O(log n).
 * log10: digits = floor(log10(n)) + 1 for n > 0. Floating point can be off
 *        for values near powers of 10 when n is huge (> 2^53), so the loop is safer.
 */
#include <stdio.h>
#include <math.h>
#include <assert.h>

int digits_loop(long long n)
{
    if (n == 0) return 1;
    int c = 0;
    while (n != 0) { n /= 10; c++; }   /* works for negatives too (truncates toward 0) */
    return c;
}

int digits_log(long long n)
{
    if (n == 0) return 1;
    if (n < 0) n = -n;
    return (int)floor(log10((double)n)) + 1;
}

int main(void)
{
    long long t[] = {0, 7, -45, 1000, 999999, 123456789012LL};
    int e[] = {1, 1, 2, 4, 6, 12};
    for (int i = 0; i < 6; i++) {
        assert(digits_loop(t[i]) == e[i]);
        assert(digits_log(t[i]) == e[i]);
    }
    printf("p01 OK\n");
    return 0;
}
