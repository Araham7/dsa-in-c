/* Problem 14: Euler's totient phi(n) = count of 1..n coprime to n.
 *   (a) one n: phi = n * prod(1 - 1/p), done as result -= result / p   O(sqrt n)
 *   (b) all n <= N with a sieve: phi[i] = i; for each prime p,
 *       phi[m] -= phi[m] / p for every multiple m of p.            O(N log log N)
 * Check against brute force gcd counting.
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
        result -= result / p;              /* multiply by (1 - 1/p) */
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
        if (ph[p] == p)                    /* untouched -> p is prime */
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
