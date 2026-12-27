/* प्रश्न 38: *, / या % के बिना दो int का भाग। शून्य की ओर काटें।
 *             INT_MIN / -1 को INT_MAX पर सीमित करें।
 * बाइनरी में लंबा भाग: बिट k 31 से 0 तक, अगर (divisor << k) बचे
 * भाज्य में समाए, उसे घटाएँ और भागफल का बिट k सेट करें।
 * INT_MIN पर ओवरफ़्लो से बचने के लिए अऋणात्मक 64-bit मानों के साथ काम करें।  O(32)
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
        if ((b << k) <= a) {               /* b * 2^k समाता है */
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
