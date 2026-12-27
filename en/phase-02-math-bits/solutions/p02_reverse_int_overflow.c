/* Problem 02: Reverse the digits of a 32-bit int. If the result does not fit
 *             in int, return 0. Keep the sign: -123 -> -321, 120 -> 21.
 * Approach: r = r*10 + d, but BEFORE that check r won't leave the int range:
 *   if r > INT_MAX/10  (or r == INT_MAX/10 and d > 7) -> overflow
 *   if r < INT_MIN/10  (or r == INT_MIN/10 and d < -8) -> overflow
 * Working with negative n directly: in C, n % 10 is negative for negative n.
 */
#include <stdio.h>
#include <limits.h>
#include <assert.h>

int reverse_int(int n)
{
    int r = 0;
    while (n != 0) {
        int d = n % 10;                           /* -3 for n = -123 */
        n /= 10;
        if (r > INT_MAX / 10 || (r == INT_MAX / 10 && d > 7)) return 0;
        if (r < INT_MIN / 10 || (r == INT_MIN / 10 && d < -8)) return 0;
        r = r * 10 + d;
    }
    return r;
}

int main(void)
{
    assert(reverse_int(123) == 321);
    assert(reverse_int(-123) == -321);
    assert(reverse_int(120) == 21);
    assert(reverse_int(0) == 0);
    assert(reverse_int(1534236469) == 0);         /* 9646324351 overflows */
    assert(reverse_int(-2147483648) == 0);
    assert(reverse_int(1463847412) == 2147483641);/* fits exactly */
    printf("p02 OK\n");
    return 0;
}
