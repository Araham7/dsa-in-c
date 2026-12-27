/*
 * 13_prime_check_sqrt.c
 * ---------------------
 * Topic : O(n) vs O(sqrt n). Check karna ki n prime hai ya nahi.
 *
 * Samajh: agar n = a * b jahan a <= b, to a <= sqrt(n). Isliye agar sqrt(n) tak
 * koi divisor nahi, to bilkul nahi. Loop condition: i * i <= n.
 *
 * ZARURI: yahan complexity VALUE n mein naapi jaati hai. n ~ 10^12 ke liye,
 * sqrt(n) = 10^6 steps (tez) jabki n steps ~15 minute lete.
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
    for (long long i = 2; i * i <= n; i++) {  /* i*i dheeme sqrt() aur float errors se bachata hai */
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
    /* ek badi sankhya: sirf tez version vyavaharik hai */
    divs = 0;
    long long big = 1000000000039LL;           /* 10^12 ke paas ek prime */
    printf("\nis_prime_fast(%lld) = %d using %lld divisions\n", big, is_prime_fast(big), divs);
    return 0;
}
