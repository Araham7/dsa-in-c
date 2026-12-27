/*
 * 07_divisors.c
 * -------------
 * Topic : Listing divisors in O(sqrt n), and divisor-count / divisor-sum
 *         formulas from the prime factorisation.
 *
 * Divisors come in PAIRS (d, n/d):  36 -> (1,36) (2,18) (3,12) (4,9) (6,6)
 * So we only loop d up to sqrt(n) and record both d and n/d
 * (careful: when d == n/d record it once).
 *
 * If n = p1^e1 * p2^e2 * ... then
 *   number of divisors  d(n) = (e1 + 1)(e2 + 1)...
 *   sum of divisors     s(n) = prod (p^(e+1) - 1) / (p - 1)
 *   360 = 2^3 3^2 5  -> d = 4*3*2 = 24
 */

#include <stdio.h>
#include <assert.h>

int list_divisors(long long n, long long *out)
{
    int small = 0, large = 0;
    long long big[200];                 /* the n/d halves, collected in reverse */
    for (long long d = 1; d * d <= n; d++) {
        if (n % d == 0) {
            out[small++] = d;
            if (d != n / d) big[large++] = n / d;
        }
    }
    for (int i = large - 1; i >= 0; i--) out[small++] = big[i];   /* keep sorted order */
    return small;
}

int count_divisors(long long n)          /* via the formula */
{
    int total = 1;
    for (long long p = 2; p * p <= n; p++) {
        int e = 0;
        while (n % p == 0) { n /= p; e++; }
        total *= (e + 1);
    }
    if (n > 1) total *= 2;               /* leftover prime with exponent 1 */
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
