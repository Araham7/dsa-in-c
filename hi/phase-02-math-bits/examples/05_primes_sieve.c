/*
 * 05_primes_sieve.c
 * -----------------
 * विषय : अभाज्यता जाँच और Sieve of Eratosthenes।
 *
 * Trial division: भाजक 2..sqrt(n) जाँचें                  हर संख्या O(sqrt n)
 * Sieve: N तक के सभी अभाज्य एक साथ खोजें                  O(N log log N)
 *
 *   शुरुआत: 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20
 *   p=2 : काटें 4 6 8 10 12 14 16 18 20
 *   p=3 : काटें 9 15           (6, 12, 18 पहले से कटे; p*p = 9 से शुरू)
 *   p=5 : 25 > 20 -> रुकें। बिना कटी संख्याएँ अभाज्य हैं।
 *   अभाज्य: 2 3 5 7 11 13 17 19
 *
 * p*p से क्यों शुरू? हर छोटे गुणज k*p (k < p) का एक छोटा अभाज्य
 * गुणनखंड है और वह पहले ही कट चुका था।
 */

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

int is_prime(long long n)
{
    if (n < 2) return 0;
    if (n < 4) return 1;                     /* 2 और 3 */
    if (n % 2 == 0 || n % 3 == 0) return 0;
    /* 3 से बड़ा हर अभाज्य 6k - 1 या 6k + 1 रूप का है -> सिर्फ़ उन्हें जाँचें */
    for (long long i = 5; i * i <= n; i += 6)
        if (n % i == 0 || n % (i + 2) == 0) return 0;
    return 1;
}

/* एक ऐरे लौटाता है जहाँ is_p[i] == 1 तभी जब i अभाज्य हो (कॉलर मुक्त करता है) */
char *sieve(int N)
{
    char *is_p = malloc(N + 1);
    if (!is_p) return NULL;
    for (int i = 0; i <= N; i++) is_p[i] = 1;
    is_p[0] = 0;
    if (N >= 1) is_p[1] = 0;
    for (long long p = 2; p * p <= N; p++) {
        if (!is_p[p]) continue;              /* p भाज्य है: उसके गुणज पहले हो चुके */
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

    for (int i = 0; i <= N; i++) assert(is_p[i] == is_prime(i));   /* दोनों सहमत हैं */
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
