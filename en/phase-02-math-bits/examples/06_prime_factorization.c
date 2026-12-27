/*
 * 06_prime_factorization.c
 * ------------------------
 * Topic : Breaking n into primes:  360 = 2^3 * 3^2 * 5
 *
 * Method 1 (trial division, O(sqrt n)):
 *   for d = 2, 3, 4, ... while d*d <= n:
 *       while d divides n: record d, n /= d
 *   if n > 1 at the end, the leftover n is itself a prime.
 *   (Composite d never divides: its prime factors were removed earlier.)
 *
 * Method 2 (smallest-prime-factor sieve): precompute spf[x] for all x <= N
 *   in O(N log log N); then factor any x <= N in O(log x) by repeatedly
 *   dividing by spf[x]. Best when you must factor MANY numbers.
 */

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

void factorize(long long n)
{
    printf("%lld =", n);
    int first = 1;
    for (long long d = 2; d * d <= n; d++) {
        int e = 0;
        while (n % d == 0) { n /= d; e++; }
        if (e > 0) {
            printf("%s %lld^%d", first ? "" : " *", d, e);
            first = 0;
        }
    }
    if (n > 1) printf("%s %lld^1", first ? "" : " *", n);   /* leftover prime */
    printf("\n");
}

int *build_spf(int N)
{
    int *spf = malloc((N + 1) * sizeof *spf);
    if (!spf) return NULL;
    for (int i = 0; i <= N; i++) spf[i] = i;           /* assume prime */
    for (long long p = 2; p * p <= N; p++)
        if (spf[p] == p)                               /* p is prime */
            for (long long m = p * p; m <= N; m += p)
                if (spf[m] == m) spf[m] = (int)p;      /* first (smallest) prime to reach m */
    return spf;
}

void factorize_spf(int x, const int *spf)
{
    printf("%d =", x);
    while (x > 1) {
        printf(" %d", spf[x]);
        x /= spf[x];                                   /* O(log x) steps */
    }
    printf("\n");
}

int main(void)
{
    factorize(360);
    factorize(97);
    factorize(1000000007LL * 3);
    factorize(600851475143LL);

    int *spf = build_spf(100000);
    if (!spf) return 1;
    factorize_spf(360, spf);
    factorize_spf(99991, spf);
    factorize_spf(65536, spf);
    assert(spf[91] == 7 && spf[97] == 97);
    free(spf);
    return 0;
}
