/* प्रश्न 08: NESTED recursion - Ackermann फ़ंक्शन।
 *   A(0, n) = n + 1
 *   A(m, 0) = A(m - 1, 1)
 *   A(m, n) = A(m - 1, A(m, n - 1))      <- argument ख़ुद एक recursive call है
 * यह किसी भी घातांकी से तेज़ बढ़ता है; सिर्फ़ बहुत छोटे इनपुट संभव हैं।
 * जाँचने के closed forms: A(1,n) = n + 2, A(2,n) = 2n + 3, A(3,n) = 2^(n+3) - 3
 */
#include <stdio.h>
#include <assert.h>

static long long calls;

long long A(long long m, long long n)
{
    calls++;
    if (m == 0) return n + 1;
    if (n == 0) return A(m - 1, 1);
    return A(m - 1, A(m, n - 1));
}

int main(void)
{
    for (int n = 0; n <= 10; n++) {
        assert(A(1, n) == n + 2);
        assert(A(2, n) == 2 * n + 3);
    }
    for (int n = 0; n <= 6; n++) assert(A(3, n) == (1LL << (n + 3)) - 3);
    calls = 0;
    printf("A(3,6) = %lld using %lld calls\n", A(3, 6), calls);
    printf("p08 OK\n");
    return 0;
}
