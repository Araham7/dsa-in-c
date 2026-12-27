/* Problems 19-23: Ye recurrences hal karo, phir numerically CHECK karo.
 *
 *  P19  T(n) = T(n-1) + 1,   T(0) = 0  ->  T(n) = n                 Theta(n)
 *  P20  T(n) = T(n-1) + n,   T(0) = 0  ->  T(n) = n(n+1)/2          Theta(n^2)
 *  P21  T(n) = 2T(n-1) + 1,  T(0) = 0  ->  T(n) = 2^n - 1           Theta(2^n)
 *  P22  T(n) = T(n/2) + 1,   T(1) = 1  ->  T(n) = log2(n) + 1       Theta(log n)
 *  P23  T(n) = 2T(n/2) + n,  T(1) = 1  ->  T(n) = n log2(n) + n     Theta(n log n)
 * (P22/P23 ke theek formulas n ke 2 ki power hone par sahi hain; integer division n/2 use hota hai.)
 */
#include <stdio.h>
#include <assert.h>

long long T19(int n) { return n == 0 ? 0 : T19(n - 1) + 1; }
long long T20(int n) { return n == 0 ? 0 : T20(n - 1) + n; }
long long T21(int n) { return n == 0 ? 0 : 2 * T21(n - 1) + 1; }
long long T22(long long n) { return n == 1 ? 1 : T22(n / 2) + 1; }
long long T23(long long n) { return n == 1 ? 1 : 2 * T23(n / 2) + n; }

int main(void)
{
    for (int n = 0; n <= 2000; n++) {
        assert(T19(n) == n);
        assert(T20(n) == (long long)n * (n + 1) / 2);
    }
    for (int n = 0; n <= 60; n++)
        assert(T21(n) == (1LL << n) - 1);
    for (int k = 0; k <= 40; k++) {
        long long n = 1LL << k;                 /* n = 2^k, log2 n = k */
        assert(T22(n) == k + 1);
        assert(T23(n) == n * k + n);
    }
    printf("P19-P23 closed forms verified\n");
    return 0;
}
