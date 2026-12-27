/*
 * 07_divisors.c
 * -------------
 * Topic : O(sqrt n) mein divisors list karna, aur prime factorisation se
 *         divisor-count / divisor-sum formulas.
 *
 * Divisors JODIYON (d, n/d) mein aate hain:  36 -> (1,36) (2,18) (3,12) (4,9) (6,6)
 * Isliye hum d ko sirf sqrt(n) tak loop karte hain aur d aur n/d dono note karte hain
 * (dhyaan do: jab d == n/d to ek hi baar note karo).
 *
 * Agar n = p1^e1 * p2^e2 * ... to
 *   divisors ki sankhya  d(n) = (e1 + 1)(e2 + 1)...
 *   divisors ka jod      s(n) = prod (p^(e+1) - 1) / (p - 1)
 *   360 = 2^3 3^2 5  -> d = 4*3*2 = 24
 */

#include <stdio.h>
#include <assert.h>

int list_divisors(long long n, long long *out)
{
    int small = 0, large = 0;
    long long big[200];                 /* n/d wale aadhe, ulte kram mein jama kiye */
    for (long long d = 1; d * d <= n; d++) {
        if (n % d == 0) {
            out[small++] = d;
            if (d != n / d) big[large++] = n / d;
        }
    }
    for (int i = large - 1; i >= 0; i--) out[small++] = big[i];   /* sorted kram rakho */
    return small;
}

int count_divisors(long long n)          /* formula ke through */
{
    int total = 1;
    for (long long p = 2; p * p <= n; p++) {
        int e = 0;
        while (n % p == 0) { n /= p; e++; }
        total *= (e + 1);
    }
    if (n > 1) total *= 2;               /* exponent 1 wala bacha prime */
    return total;
}

long long sum_divisors(long long n)
{
    long long total = 1;
    for (long long p = 2; p * p <= n; p++) {
        if (n % p) continue;
        long long term = 1, pk = 1;      /* 1 + p + p^2 + ... + p^e */
        while (n % p == 0) { n /= p; pk *= p; term += pk; }
        total *= term;
    }
    if (n > 1) total *= (1 + n);
    return total;
}

int main(void)
{
    long long d[400];
    int k = list_divisors(36, d);
    printf("divisors of 36: ");
    for (int i = 0; i < k; i++) printf("%lld ", d[i]);
    printf("(count %d)\n", k);

    printf("d(360) = %d, s(360) = %lld\n", count_divisors(360), sum_divisors(360));
    assert(count_divisors(360) == 24);
    assert(sum_divisors(360) == 1170);
    assert(list_divisors(360, d) == 24);

    long long sum = 0;
    k = list_divisors(1000000, d);
    for (int i = 0; i < k; i++) sum += d[i];
    assert(sum == sum_divisors(1000000));
    printf("10^6 has %d divisors summing to %lld\n", k, sum);
    return 0;
}
