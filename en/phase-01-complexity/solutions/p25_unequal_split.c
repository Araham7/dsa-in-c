/* Problem 25: T(n) = T(n/3) + T(2n/3) + n, T(n) = 1 for n < 3.
 * Recursion tree: every complete level sums to n; the tallest path has
 * log_{3/2} n levels  ->  Theta(n log n).  (Master Theorem cannot handle this.)
 * Check: T(n) / (n log2 n) should stay roughly constant.
 */
#include <stdio.h>
#include <math.h>
#include <assert.h>

#define MAXN 3000000
static double memo[MAXN + 1];

double T(int n)
{
    if (n < 3) return 1;
    if (memo[n] != 0) return memo[n];
    return memo[n] = T(n / 3) + T(2 * n / 3) + n;
}

int main(void)
{
    double prev = 0;
    for (int n = 1000; n <= MAXN; n *= 3) {
        double r = T(n) / (n * log2(n));
        printf("n=%8d  T(n)/(n log2 n) = %.4f\n", n, r);
        if (prev) assert(fabs(r - prev) < 0.15);   /* settles to a constant */
        prev = r;
    }
    printf("p25 OK\n");
    return 0;
}
