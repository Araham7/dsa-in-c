/* Problem 02: 32-bit int ke digits ulto. Agar result int mein na aaye
 *             to 0 return karo. Sign rakho: -123 -> -321, 120 -> 21.
 * Approach: r = r*10 + d, par usse PEHLE check karo ki r int range se bahar na jaaye:
 *   if r > INT_MAX/10  (or r == INT_MAX/10 and d > 7) -> overflow
 *   if r < INT_MIN/10  (or r == INT_MIN/10 and d < -8) -> overflow
 * Negative n ke saath seedha kaam: C mein negative n ke liye n % 10 negative hai.
 */
#include <stdio.h>
#include <limits.h>
#include <assert.h>

int reverse_int(int n)
{
    int r = 0;
    while (n != 0) {
        int d = n % 10;                           /* n = -123 ke liye -3 */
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
    assert(reverse_int(1534236469) == 0);         /* 9646324351 overflow karta hai */
    assert(reverse_int(-2147483648) == 0);
    assert(reverse_int(1463847412) == 2147483641);/* theek fit hota hai */
    printf("p02 OK\n");
    return 0;
}
