/*
 * 13_prime_check_sqrt.c
 * ---------------------
 * Topic : O(n) vs O(sqrt n). Checking if n is prime.
 *
 * Insight: if n = a * b with a <= b, then a <= sqrt(n). So if no divisor
 * exists up to sqrt(n), there is none at all. Loop condition: i * i <= n.
 *
 * IMPORTANT: complexity is measured in the VALUE n here. For n ~ 10^12,
 * sqrt(n) = 10^6 steps (fast) while n steps would take ~15 minutes.
 */

#include <stdio.h>
#include <assert.h>

static long long divs;

int is_prime_slow(long long n)               /* O(n) */
{
    if (n < 2) return 0;
    for (long long i = 2; i < n; i++) {
        divs++;
        if (n % i == 0) return 0;
    }
    return 1;
}

int is_prime_fast(long long n)               /* O(sqrt n) */
{
    if (n < 2) return 0;
    for (long long i = 2; i * i <= n; i++) {  /* i*i avoids slow sqrt() and float errors */
        divs++;
        if (n % i == 0) return 0;
    }
    return 1;
}

int main(void)
{
    long long primes[] = {97, 9973, 999983, 99999989};
    printf("%12s %16s %14s\n", "prime n", "slow divisions", "fast divisions");
    for (int k = 0; k < 4; k++) {
        long long n = primes[k], s, f;
        divs = 0; assert(is_prime_slow(n)); s = divs;
        divs = 0; assert(is_prime_fast(n)); f = divs;
        printf("%12lld %16lld %14lld\n", n, s, f);
    }
    /* a large number: only the fast version is practical */
    divs = 0;
    long long big = 1000000000039LL;           /* a prime near 10^12 */
    printf("\nis_prime_fast(%lld) = %d using %lld divisions\n", big, is_prime_fast(big), divs);
    return 0;
}
