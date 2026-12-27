/* Problem 14: Euler ka totient phi(n) = 1..n mein n ke coprime numbers ki ginti.
 *   (a) ek n: phi = n * prod(1 - 1/p), result -= result / p ke roop mein   O(sqrt n)
 *   (b) sieve se saare n <= N: phi[i] = i; har prime p ke liye,
 *       p ke har multiple m ke liye phi[m] -= phi[m] / p.            O(N log log N)
 * Brute force gcd ginti se check karo.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

long long gcd(long long a, long long b) { while (b) { long long t = a % b; a = b; b = t; } return a; }

long long phi(long long n)
{
    long long result = n;
    for (long long p = 2; p * p <= n; p++) {
        if (n % p) continue;
        while (n % p == 0) n /= p;
        result -= result / p;              /* (1 - 1/p) se guna */
    }
    if (n > 1) result -= result / n;
    return result;
}

int main(void)
{
    int N = 2000;
    int *ph = malloc((N + 1) * sizeof *ph);
    if (!ph) return 1;
    for (int i = 0; i <= N; i++) ph[i] = i;
    for (int p = 2; p <= N; p++)
        if (ph[p] == p)                    /* bina chhua -> p prime hai */
            for (int m = p; m <= N; m += p) ph[m] -= ph[m] / p;

    for (int n = 1; n <= N; n++) {
        int brute = 0;
        for (int k = 1; k <= n; k++) if (gcd(k, n) == 1) brute++;
        assert(brute == ph[n] && phi(n) == ph[n]);
    }
    assert(phi(36) == 12 && phi(97) == 96 && phi(1000000007LL) == 1000000006LL);
    free(ph);
    printf("phi(36)=12 phi(97)=96\np14 OK\n");
    return 0;
}
