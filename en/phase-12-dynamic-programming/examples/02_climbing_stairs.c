/* Example 02: Counting with DP - climbing stairs.
 *
 * You can climb 1 or 2 steps at a time. Ways to reach step n?
 *   ways(n) = ways(n-1) + ways(n-2)   (the LAST move was a 1-step or a 2-step)
 * General version: allowed step sizes S = {s1, s2, ...}, some steps BROKEN:
 *   ways(i) = 0 if i is broken, else sum of ways(i - s) for s in S
 * The DP RECIPE we will use for every problem:
 *   1. STATE      what does dp[i] mean?               "ways to stand on step i"
 *   2. TRANSITION how does dp[i] use smaller states?  "sum over the last move"
 *   3. BASE CASE  dp[0] = 1 (one way to stand at the bottom: do nothing)
 *   4. ORDER      i = 1, 2, ..., n  (every dependency is smaller)
 *   5. ANSWER     dp[n]
 * Checked against brute-force enumeration of all move sequences.
 */
#include <stdio.h>
#include <assert.h>
#include "../solutions/rnd.h"

#define MOD 1000000007LL

long long ways(int n, const int *steps, int k, const char *broken)
{
    long long dp[200] = {0};
    dp[0] = 1;
    for (int i = 1; i <= n; i++) {
        if (broken[i]) continue;                       /* dp[i] stays 0 */
        for (int j = 0; j < k; j++) if (i - steps[j] >= 0) dp[i] = (dp[i] + dp[i - steps[j]]) % MOD;
    }
    return dp[n];
}

static long long brute(int at, int n, const int *steps, int k, const char *broken)
{
    if (at == n) return 1;
    long long c = 0;
    for (int j = 0; j < k; j++) { int nx = at + steps[j]; if (nx <= n && !broken[nx]) c += brute(nx, n, steps, k, broken); }
    return c;
}

int main(void)
{
    int s12[] = {1, 2};
    char none[200] = {0};
    printf("stairs with 1 or 2 steps: n=10 -> %lld ways, n=45 -> %lld ways (mod 1e9+7)\n", ways(10, s12, 2, none), ways(45, s12, 2, none));
    assert(ways(10, s12, 2, none) == 89);
    for (int it = 0; it < 2000; it++) {
        int n = rnd(0, 18), k = rnd(1, 3), st[3];
        for (int j = 0; j < k; j++) st[j] = rnd(1, 4);
        char br[200] = {0};
        for (int i = 1; i < n; i++) br[i] = rnd(0, 6) == 0;
        assert(ways(n, st, k, br) == brute(0, n, st, k, br));
    }
    printf("counting DP OK\n");
    return 0;
}
