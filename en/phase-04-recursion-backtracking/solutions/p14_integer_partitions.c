/* Problem 14: Number of ways to write n as a sum of positive integers, ignoring
 *             order (integer partitions).  p(4) = 5: 4, 3+1, 2+2, 2+1+1, 1+1+1+1
 * Count partitions of n using parts no bigger than m:
 *   P(n, m) = P(n - m, m)   (use at least one part of size m)
 *           + P(n, m - 1)   (use no part of size m)
 *   P(0, m) = 1, P(n, 0) = 0 for n > 0, P(n, m) = P(n, n) if m > n
 * Memoized. p(100) = 190569292.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

#define MAXN 201
static long long memo[MAXN][MAXN];

long long P(int n, int m)
{
    if (n == 0) return 1;
    if (m == 0) return 0;
    if (m > n) return P(n, n);
    if (memo[n][m] >= 0) return memo[n][m];
    return memo[n][m] = P(n - m, m) + P(n, m - 1);
}

int main(void)
{
    memset(memo, -1, sizeof memo);
    long long first[] = {1, 1, 2, 3, 5, 7, 11, 15, 22, 30, 42};
    for (int n = 0; n <= 10; n++) assert(P(n, n) == first[n]);
    assert(P(100, 100) == 190569292LL);
    printf("p(100) = %lld, p(200) = %lld\np14 OK\n", P(100, 100), P(200, 200));
    return 0;
}
