/*
 * 06_prime_factorization.c
 * ------------------------
 * विषय : n को अभाज्यों में तोड़ना:  360 = 2^3 * 3^2 * 5
 *
 * तरीका 1 (trial division, O(sqrt n)):
 *   d = 2, 3, 4, ... के लिए जब तक d*d <= n:
 *       जब तक d n को विभाजित करे: d दर्ज करें, n /= d
 *   अंत में n > 1 हो तो बचा n स्वयं एक अभाज्य है।
 *   (भाज्य d कभी विभाजित नहीं करता: उसके अभाज्य गुणनखंड पहले हट चुके।)
 *
 * तरीका 2 (smallest-prime-factor sieve): सभी x <= N के लिए spf[x] पहले से
 *   O(N log log N) में निकालें; फिर किसी भी x <= N को O(log x) में बार-बार
 *   spf[x] से भाग देकर गुणनखंड करें। जब बहुत संख्याओं का गुणनखंड करना हो तब सबसे अच्छा।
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
    if (n > 1) printf("%s %lld^1", first ? "" : " *", n);   /* बचा हुआ अभाज्य */
    printf("\n");
}

int *build_spf(int N)
{
    int *spf = malloc((N + 1) * sizeof *spf);
    if (!spf) return NULL;
    for (int i = 0; i <= N; i++) spf[i] = i;           /* अभाज्य मानें */
    for (long long p = 2; p * p <= N; p++)
        if (spf[p] == p)                               /* p अभाज्य है */
            for (long long m = p * p; m <= N; m += p)
                if (spf[m] == m) spf[m] = (int)p;      /* m तक पहुँचने वाला पहला (सबसे छोटा) अभाज्य */
    return spf;
}

void factorize_spf(int x, const int *spf)
{
    printf("%d =", x);
    while (x > 1) {
        printf(" %d", spf[x]);
        x /= spf[x];                                   /* O(log x) चरण */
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
