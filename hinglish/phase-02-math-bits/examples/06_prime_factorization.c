/*
 * 06_prime_factorization.c
 * ------------------------
 * Topic : n ko primes mein todna:  360 = 2^3 * 3^2 * 5
 *
 * Tareeka 1 (trial division, O(sqrt n)):
 *   d = 2, 3, 4, ... ke liye jab tak d*d <= n:
 *       jab tak d n ko kaate: d note karo, n /= d
 *   aakhir mein n > 1 ho to bacha n khud ek prime hai.
 *   (Composite d kabhi nahi kaat-ta: uske prime factors pehle hat chuke.)
 *
 * Tareeka 2 (smallest-prime-factor sieve): saare x <= N ke liye spf[x] pehle se
 *   O(N log log N) mein nikaalo; phir kisi bhi x <= N ko O(log x) mein baar baar
 *   spf[x] se bhaag dekar factor karo. Jab BAHUT numbers factor karne hon tab sabse achha.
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
    if (n > 1) printf("%s %lld^1", first ? "" : " *", n);   /* bacha hua prime */
    printf("\n");
}

int *build_spf(int N)
{
    int *spf = malloc((N + 1) * sizeof *spf);
    if (!spf) return NULL;
    for (int i = 0; i <= N; i++) spf[i] = i;           /* prime maano */
    for (long long p = 2; p * p <= N; p++)
        if (spf[p] == p)                               /* p prime hai */
            for (long long m = p * p; m <= N; m += p)
                if (spf[m] == m) spf[m] = (int)p;      /* m tak pahunchne wala pehla (sabse chhota) prime */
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
