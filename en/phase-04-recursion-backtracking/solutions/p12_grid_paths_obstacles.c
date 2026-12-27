/* Problem 12: Count paths from top-left to bottom-right moving only RIGHT or
 *             DOWN, avoiding blocked cells.
 *   paths(r, c) = 0 if blocked or outside
 *               = 1 if (r, c) is the target
 *               = paths(r + 1, c) + paths(r, c + 1)
 * Memoize on (r, c): O(R * C). Verified against a bottom-up DP table.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "common_rand.h"

#define MX 14
static int R, C, blocked[MX][MX];
static long long memo[MX][MX];

long long paths(int r, int c)
{
    if (r >= R || c >= C || blocked[r][c]) return 0;
    if (r == R - 1 && c == C - 1) return 1;
    if (memo[r][c] >= 0) return memo[r][c];
    return memo[r][c] = paths(r + 1, c) + paths(r, c + 1);
}

int main(void)
{
    for (int t = 0; t < 500; t++) {
        R = rnd_range(1, MX); C = rnd_range(1, MX);
        for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) blocked[i][j] = (rnd_range(0, 5) == 0);
        memset(memo, -1, sizeof memo);
        long long dp[MX + 1][MX + 1];
        memset(dp, 0, sizeof dp);
        for (int i = R - 1; i >= 0; i--)
            for (int j = C - 1; j >= 0; j--)
                dp[i][j] = blocked[i][j] ? 0 : (i == R - 1 && j == C - 1) ? 1 : dp[i + 1][j] + dp[i][j + 1];
        assert(paths(0, 0) == dp[0][0]);
    }
    R = C = 14;
    memset(blocked, 0, sizeof blocked); memset(memo, -1, sizeof memo);
    assert(paths(0, 0) == 10400600);             /* C(26, 13) on an open grid */
    printf("p12 OK\n");
    return 0;
}
