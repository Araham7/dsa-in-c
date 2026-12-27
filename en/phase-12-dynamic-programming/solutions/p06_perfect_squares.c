/* Problem 06: Fewest perfect squares that sum to n.   12 -> 3 (4+4+4);  13 -> 2 (4+9)
 * Unbounded "coin change" with coins 1, 4, 9, 16, ...:
 *   dp[n] = 1 + min over squares s <= n of dp[n - s]     O(n sqrt n)
 * Math check (Lagrange / Legendre): the answer is always <= 4; it is 4 exactly when
 * n = 4^a (8b + 7). We verify the DP against that theorem for every n <= 20000.
 */
#include <stdio.h>
#include <math.h>
#include <assert.h>

int squares(int n, int *dp)
{
    dp[0] = 0;
    for (int i = 1; i <= n; i++) {
        dp[i] = i;                                     /* all 1s */
        for (int s = 1; s * s <= i; s++) if (dp[i - s * s] + 1 < dp[i]) dp[i] = dp[i - s * s] + 1;
    }
    return dp[n];
}

static int theorem(int n)
{
    int r = (int)sqrt((double)n);
    if (r * r == n) return 1;
    for (int a = 1; a * a <= n; a++) { int b = (int)sqrt((double)(n - a * a)); for (int t = b - 1; t <= b + 1; t++) if (t >= 0 && t * t == n - a * a) return 2; }
    int m = n;
    while (m % 4 == 0) m /= 4;
    return m % 8 == 7 ? 4 : 3;
}

int main(void)
{
    static int dp[20001];
    squares(20000, dp);
    assert(dp[12] == 3 && dp[13] == 2);
    for (int n = 1; n <= 20000; n++) assert(dp[n] == theorem(n));
    printf("p06 OK\n");
    return 0;
}
