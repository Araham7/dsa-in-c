/* Example 09: DP on a GRID - unique paths, obstacles, minimum path sum.
 * Moves: only RIGHT or DOWN, from the top-left to the bottom-right.
 *   ways[r][c] = ways[r-1][c] + ways[r][c-1]          (0 on an obstacle)
 *   cost[r][c] = grid[r][c] + min(cost[r-1][c], cost[r][c-1])
 * Without obstacles, ways = C(R+C-2, R-1) - a nice check.
 * One row of memory is enough: ways[c] += ways[c-1] going left to right.
 * Real life: a delivery robot in a warehouse grid; the cheapest route on a toll map
 * where you can only move east or south.
 * Checked against brute-force path enumeration and the binomial formula.
 */
#include <stdio.h>
#include <assert.h>
#include "../solutions/rnd.h"

#define MAXC 20
long long unique_paths(int R, int C, char blocked[][MAXC])
{
    long long w[MAXC] = {0};
    w[0] = !blocked[0][0];
    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++) {
            if (blocked[r][c]) { w[c] = 0; continue; }
            if (c) w[c] += w[c - 1];                   /* w[c] already holds the value from the row above */
        }
    return w[C - 1];
}

int min_path_sum(int R, int C, int g[][MAXC])
{
    int dp[MAXC][MAXC];
    for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) {
        if (!r && !c) dp[r][c] = g[r][c];
        else if (!r) dp[r][c] = dp[r][c - 1] + g[r][c];
        else if (!c) dp[r][c] = dp[r - 1][c] + g[r][c];
        else dp[r][c] = g[r][c] + (dp[r - 1][c] < dp[r][c - 1] ? dp[r - 1][c] : dp[r][c - 1]);
    }
    return dp[R - 1][C - 1];
}

static long long bways(int r, int c, int R, int C, char b[][MAXC]) { if (r >= R || c >= C || b[r][c]) return 0; if (r == R - 1 && c == C - 1) return 1; return bways(r + 1, c, R, C, b) + bways(r, c + 1, R, C, b); }
static int bmin(int r, int c, int R, int C, int g[][MAXC]) { if (r == R - 1 && c == C - 1) return g[r][c]; int best = 1 << 30; if (r + 1 < R) { int x = bmin(r + 1, c, R, C, g); if (x < best) best = x; } if (c + 1 < C) { int x = bmin(r, c + 1, R, C, g); if (x < best) best = x; } return g[r][c] + best; }

int main(void)
{
    char none[MAXC][MAXC] = {{0}};
    long long binom = 1;                               /* C(32, 16) for an 17 x 17 grid */
    for (int i = 1; i <= 16; i++) binom = binom * (16 + i) / i;
    assert(unique_paths(17, 17, none) == binom);
    printf("17 x 17 grid: %lld monotone paths\n", binom);
    char b[MAXC][MAXC];
    int g[MAXC][MAXC];
    for (int it = 0; it < 2000; it++) {
        int R = rnd(1, 8), C = rnd(1, 8);
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) { b[r][c] = rnd(0, 5) == 0; g[r][c] = rnd(0, 9); }
        assert(unique_paths(R, C, b) == bways(0, 0, R, C, b));
        assert(min_path_sum(R, C, g) == bmin(0, 0, R, C, g));
    }
    printf("grid DP OK\n");
    return 0;
}
