/* Problem 11: (prime, exponent) jodiyon mein prime factorisation.
 *   360 -> (2,3) (3,2) (5,1)
 * sqrt(n) tak trial division; bacha > 1 prime hai.
 */
#include <stdio.h>
#include <assert.h>

typedef struct { long long p; int e; } Factor;

int factorize(long long n, Factor *out)
{
    int k = 0;
    for (long long d = 2; d * d <= n; d++) {
        if (n % d) continue;
        int e = 0;
        while (n % d == 0) { n /= d; e++; }
        out[k++] = (Factor){d, e};
    }
    if (n > 1) out[k++] = (Factor){n, 1};
    return k;
}

int main(void)
{
    Factor f[64];
    int k = factorize(360, f);
    assert(k == 3 && f[0].p == 2 && f[0].e == 3 && f[1].p == 3 && f[1].e == 2 && f[2].p == 5);

    k = factorize(1, f);           assert(k == 0);
    k = factorize(97, f);          assert(k == 1 && f[0].p == 97);
    k = factorize(1LL << 40, f);   assert(k == 1 && f[0].e == 40);
    k = factorize(999999000001LL, f);   /* = 999999000001 prime hai? guna check karo */
    long long prod = 1;
    for (int i = 0; i < k; i++) for (int j = 0; j < f[i].e; j++) prod *= f[i].p;
    assert(prod == 999999000001LL);

    k = factorize(600851475143LL, f);
    for (int i = 0; i < k; i++) printf("%lld^%d ", f[i].p, f[i].e);
    printf("\np11 OK\n");
    return 0;
}
