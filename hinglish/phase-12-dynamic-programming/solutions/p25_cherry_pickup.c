/* Problem 25: Cherry pickup. n x n grid: 1 = cherry, 0 = khaali, -1 = kaanta (blocked).
 *             (0,0) se (n-1,n-1) tak right/down chalo, phir left/up chalte hue
 *             WAPAS aao; cherries ikattha karo (ek cell ki cherry sirf ek baar li ja sakti hai).
 *             Maximum cherries (koi valid trip na ho to 0)?
 * Greedy "best path, phir bache hue par best path" FAIL hota hai. Iske bajaye DO logon ko
 * start se ek saath bhejo; t steps ke baad dono anti-diagonal
 * r + c = t par hain. State: (t, r1, r2)  (columns follow karte hain: c = t - r).
 *   dp[t][r1][r2] = grid[r1][c1] + (r1 != r2 ? grid[r2][c2] : 0)
 *                 + pichhle moves ke 4 combinations par max
 * O(n^3).  Paths ki saari jodiyon par brute force se jaancha (chhota n).
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

#define MAXN 8
#define NEG (-1000000)
int cherry(int n, int g[][MAXN])
{
    static int dp[2 * MAXN][MAXN][MAXN];
    for (int t = 0; t <= 2 * (n - 1); t++) for (int a = 0; a < n; a++) for (int b = 0; b < n; b++) dp[t][a][b] = NEG;
    if (g[0][0] < 0) return 0;
    dp[0][0][0] = g[0][0];
    for (int t = 1; t <= 2 * (n - 1); t++)
        for (int r1 = 0; r1 < n; r1++) for (int r2 = 0; r2 < n; r2++) {
            int c1 = t - r1, c2 = t - r2;
            if (c1 < 0 || c1 >= n || c2 < 0 || c2 >= n || g[r1][c1] < 0 || g[r2][c2] < 0) continue;
            int best = NEG;
            for (int d1 = 0; d1 < 2; d1++) for (int d2 = 0; d2 < 2; d2++) {   /* upar (d=1) ya left (d=0) se aaya */
                int p1 = r1 - d1, p2 = r2 - d2;
                if (p1 < 0 || p2 < 0) continue;
                if (dp[t - 1][p1][p2] > best) best = dp[t - 1][p1][p2];
            }
            if (best == NEG) continue;
            dp[t][r1][r2] = best + g[r1][c1] + (r1 != r2 ? g[r2][c2] : 0);
        }
    int r = dp[2 * (n - 1)][n - 1][n - 1];
    return r < 0 ? 0 : r;
}

/* brute: saare right/down paths ko bit strings ki tarah enumerate karo, har jodi try karo */
static int npaths, pr[4000][2 * MAXN], pc[4000][2 * MAXN];
static void gen(int n, int g[][MAXN], int r, int c, int k, int *rr, int *cc)
{
    if (g[r][c] < 0) return;
    rr[k] = r; cc[k] = c;
    if (r == n - 1 && c == n - 1) { for (int i = 0; i <= k; i++) { pr[npaths][i] = rr[i]; pc[npaths][i] = cc[i]; } npaths++; return; }
    if (r + 1 < n) gen(n, g, r + 1, c, k + 1, rr, cc);
    if (c + 1 < n) gen(n, g, r, c + 1, k + 1, rr, cc);
}

int main(void)
{
    int d[MAXN][MAXN] = {{0, 1, -1}, {1, 0, -1}, {1, 1, 1}};
    assert(cherry(3, d) == 5);
    int g[MAXN][MAXN], rr[2 * MAXN], cc[2 * MAXN];
    for (int it = 0; it < 300; it++) {
        int n = rnd(1, 5);
        for (int r = 0; r < n; r++) for (int c = 0; c < n; c++) { int x = rnd(0, 9); g[r][c] = x < 1 ? -1 : x < 5 ? 1 : 0; }
        npaths = 0;
        gen(n, g, 0, 0, 0, rr, cc);
        int best = 0, L = 2 * n - 1;
        for (int a = 0; a < npaths; a++) for (int b = a; b < npaths; b++) {
            char taken[MAXN][MAXN] = {{0}};
            int s = 0;
            for (int i = 0; i < L; i++) { if (!taken[pr[a][i]][pc[a][i]]) { taken[pr[a][i]][pc[a][i]] = 1; s += g[pr[a][i]][pc[a][i]]; } }
            for (int i = 0; i < L; i++) { if (!taken[pr[b][i]][pc[b][i]]) { taken[pr[b][i]][pc[b][i]] = 1; s += g[pr[b][i]][pc[b][i]]; } }
            if (s > best) best = s;
        }
        assert(cherry(n, g) == best);
    }
    printf("p25 OK\n");
    return 0;
}
