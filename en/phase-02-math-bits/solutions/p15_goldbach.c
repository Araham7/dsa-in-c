/* Problem 15: Goldbach: every even n > 2 is a sum of two primes (verified far
 *             beyond 10^18, never proven). For each even n <= N, find the pair
 *             p + q = n with the smallest p.
 * Approach: sieve once, then for each n try p = 2, 3, 5 ... until n - p is prime.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

int main(void)
{
    int N = 1000000;
    char *comp = calloc(N + 1, 1);
    if (!comp) return 1;
    comp[0] = comp[1] = 1;
    for (long long p = 2; p * p <= N; p++)
        if (!comp[p]) for (long long m = p * p; m <= N; m += p) comp[m] = 1;

    int worst_p = 0, worst_n = 0;
    for (int n = 4; n <= N; n += 2) {
        int p = 2;
        while (comp[p] || comp[n - p]) p++;      /* always terminates (Goldbach holds here) */
        assert(!comp[p] && !comp[n - p] && p + (n - p) == n);
        if (p > worst_p) { worst_p = p; worst_n = n; }
        if (n == 28) assert(p == 5);             /* 28 = 5 + 23 */
    }
    printf("all even n <= %d verified; hardest: %d = %d + %d\n", N, worst_n, worst_p, worst_n - worst_p);
    free(comp);
    printf("p15 OK\n");
    return 0;
}
