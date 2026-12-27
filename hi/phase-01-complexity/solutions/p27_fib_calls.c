/* प्रश्न 27: सीधा fib(n) ठीक कितनी कॉल करता है?
 *   C(0) = C(1) = 1,  C(n) = 1 + C(n-1) + C(n-2)
 * दावा: C(n) = 2*F(n+1) - 1, जहाँ F Fibonacci अनुक्रम है (F1 = F2 = 1)।
 * क्योंकि phi = 1.618... के साथ F(n) ~ phi^n / sqrt(5), समय Theta(phi^n) है।
 * (ढीली पर आसान सीमा: C(n) <= 2^n, क्योंकि हर कॉल अधिकतम 2 कॉल करता है।)
 */
#include <stdio.h>
#include <math.h>
#include <assert.h>

static long long calls;
long long fib(int n) { calls++; return n < 2 ? n : fib(n - 1) + fib(n - 2); }

int main(void)
{
    long long F[60] = {0, 1};
    for (int i = 2; i < 60; i++) F[i] = F[i - 1] + F[i - 2];

    double phi = (1 + sqrt(5)) / 2;
    for (int n = 0; n <= 32; n++) {
        calls = 0;
        assert(fib(n) == F[n]);
        assert(calls == 2 * F[n + 1] - 1);
        if (n >= 1) assert(calls <= (1LL << n) || n < 2);
        if (n % 8 == 0)
            printf("n=%2d calls=%9lld  calls/phi^n=%.3f\n", n, calls, calls / pow(phi, n));
    }
    printf("p27 OK\n");
    return 0;
}
