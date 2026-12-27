/*
 * 05_primes_sieve.c
 * -----------------
 * Topic : Primality testing aur Sieve of Eratosthenes.
 *
 * Trial division: divisors 2..sqrt(n) test karo            har number O(sqrt n)
 * Sieve: N tak ke SAARE primes ek saath dhoondho            O(N log log N)
 *
 *   Shuru: 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20
 *   p=2 : kaato 4 6 8 10 12 14 16 18 20
 *   p=3 : kaato 9 15           (6, 12, 18 pehle se kate; p*p = 9 se shuru)
 *   p=5 : 25 > 20 -> ruko. Bina kate numbers prime hain.
 *   Primes: 2 3 5 7 11 13 17 19
 *
 * p*p se kyun shuru? Har chhote multiple k*p (k < p) ka ek chhota prime
 * factor hai aur wo pehle hi kat chuka tha.
 */

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

int is_prime(long long n)
{
    if (n < 2) return 0;
    if (n < 4) return 1;                     /* 2 aur 3 */
    if (n % 2 == 0 || n % 3 == 0) return 0;
    /* 3 se bada har prime 6k - 1 ya 6k + 1 roop ka hai -> sirf unhe test karo */
    for (long long i = 5; i * i <= n; i += 6)
        if (n % i == 0 || n % (i + 2) == 0) return 0;
    return 1;
}

/* Ek array return karta hai jahan is_p[i] == 1 tabhi jab i prime ho (caller free karta hai) */
char *sieve(int N)
{
    char *is_p = malloc(N + 1);
    if (!is_p) return NULL;
    for (int i = 0; i <= N; i++) is_p[i] = 1;
    is_p[0] = 0;
    if (N >= 1) is_p[1] = 0;
    for (long long p = 2; p * p <= N; p++) {
        if (!is_p[p]) continue;              /* p composite hai: uske multiples pehle ho chuke */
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

    for (int i = 0; i <= N; i++) assert(is_p[i] == is_prime(i));   /* dono sahmat hain */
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
