/*
 * 05_primes_sieve.c
 * -----------------
 * Topic : Primality testing and the Sieve of Eratosthenes.
 *
 * Trial division: test divisors 2..sqrt(n)               O(sqrt n) per number
 * Sieve: find ALL primes <= N at once                    O(N log log N)
 *
 *   Start: 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20
 *   p=2 : cross 4 6 8 10 12 14 16 18 20
 *   p=3 : cross 9 15           (6, 12, 18 already crossed; start at p*p = 9)
 *   p=5 : 25 > 20 -> stop. Uncrossed numbers are prime.
 *   Primes: 2 3 5 7 11 13 17 19
 *
 * Why start at p*p? Every smaller multiple k*p (k < p) has a smaller prime
 * factor and was already crossed out.
 */

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

int is_prime(long long n)
{
    if (n < 2) return 0;
    if (n < 4) return 1;                     /* 2 and 3 */
    if (n % 2 == 0 || n % 3 == 0) return 0;
    /* every prime > 3 has the form 6k - 1 or 6k + 1 -> test only those */
    for (long long i = 5; i * i <= n; i += 6)
        if (n % i == 0 || n % (i + 2) == 0) return 0;
    return 1;
}

/* Returns an array where is_p[i] == 1 iff i is prime (caller frees) */
char *sieve(int N)
{
    char *is_p = malloc(N + 1);
    if (!is_p) return NULL;
    for (int i = 0; i <= N; i++) is_p[i] = 1;
    is_p[0] = 0;
    if (N >= 1) is_p[1] = 0;
    for (long long p = 2; p * p <= N; p++) {
        if (!is_p[p]) continue;              /* p is composite: its multiples are already done */
        for (long long m = p * p; m <= N; m += p)
            is_p[m] = 0;
    }
    return is_p;
}

int main(void)
{
    int N = 100;
    char *is_p = sieve(N);
    if (!is_p) return 1;
    printf("Primes <= %d:\n", N);
    int count = 0;
    for (int i = 2; i <= N; i++)
        if (is_p[i]) { printf("%d ", i); count++; }
    printf("\n(%d primes)\n", count);

    for (int i = 0; i <= N; i++) assert(is_p[i] == is_prime(i));   /* both agree */
    free(is_p);

    int big = 10000000;
    char *s = sieve(big);
    if (!s) return 1;
    int c = 0;
    for (int i = 2; i <= big; i++) c += s[i];
    printf("primes <= 10^7: %d\n", c);
    assert(c == 664579);
    free(s);

    printf("is_prime(1000000007) = %d (a popular modulus)\n", is_prime(1000000007));
    return 0;
}
