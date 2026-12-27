/* Example 03: Coin change with DP - the cases where greedy failed (Phase 11).
 *
 *   (a) MIN coins:  best[a] = 1 + min over coins c of best[a - c]          (INF if impossible)
 *   (b) number of COMBINATIONS (order doesn't matter: 1+2 == 2+1):
 *       loop COINS outside, amounts inside   ->  each coin is "decided" once
 *   (c) number of SEQUENCES (order matters: 1+2 != 2+1):
 *       loop AMOUNTS outside, coins inside
 * The loop order is the whole difference between (b) and (c) - a classic interview trap.
 * Also: rebuild WHICH coins the minimum uses, by remembering the choice.
 * Checked against brute-force recursion.
 */
#include <stdio.h>
#include <assert.h>
#include "../solutions/rnd.h"

#define INF 1000000000

int min_coins(const int *c, int k, int amount, int *used, int *nused)
{
    int best[1001], choice[1001];
    best[0] = 0;
    for (int a = 1; a <= amount; a++) {
        best[a] = INF; choice[a] = -1;
        for (int i = 0; i < k; i++) if (c[i] <= a && best[a - c[i]] + 1 < best[a]) { best[a] = best[a - c[i]] + 1; choice[a] = c[i]; }
    }
    *nused = 0;
    if (best[amount] >= INF) return -1;
    for (int a = amount; a > 0; a -= choice[a]) used[(*nused)++] = choice[a];   /* walk the choices back */
    return best[amount];
}

long long combinations(const int *c, int k, int amount)
{
    long long dp[1001] = {0};
    dp[0] = 1;
    for (int i = 0; i < k; i++)                        /* coin outside */
        for (int a = c[i]; a <= amount; a++) dp[a] += dp[a - c[i]];
    return dp[amount];
}

long long sequences(const int *c, int k, int amount)
{
    long long dp[1001] = {0};
    dp[0] = 1;
    for (int a = 1; a <= amount; a++)                  /* amount outside */
        for (int i = 0; i < k; i++) if (c[i] <= a) dp[a] += dp[a - c[i]];
    return dp[amount];
}

static int bmin(const int *c, int k, int a) { if (a == 0) return 0; int b = INF; for (int i = 0; i < k; i++) if (c[i] <= a) { int r = bmin(c, k, a - c[i]); if (r + 1 < b) b = r + 1; } return b; }
static long long bcomb(const int *c, int k, int i, int a) { if (a == 0) return 1; if (i == k) return 0; long long r = 0; for (int t = 0; t * c[i] <= a; t++) r += bcomb(c, k, i + 1, a - t * c[i]); return r; }
static long long bseq(const int *c, int k, int a) { if (a == 0) return 1; long long r = 0; for (int i = 0; i < k; i++) if (c[i] <= a) r += bseq(c, k, a - c[i]); return r; }

int main(void)
{
    int c[] = {1, 3, 4}, used[64], nu;
    assert(min_coins(c, 3, 6, used, &nu) == 2 && nu == 2 && used[0] + used[1] == 6);
    int c2[] = {1, 2, 5};
    printf("amount 5 with {1,2,5}: %lld combinations, %lld ordered sequences\n", combinations(c2, 3, 5), sequences(c2, 3, 5));
    assert(combinations(c2, 3, 5) == 4 && sequences(c2, 3, 5) == 9);
    int x[4];
    for (int it = 0; it < 2000; it++) {
        int k = rnd(1, 4), a = rnd(0, 16);
        for (int i = 0; i < k; i++) x[i] = rnd(1, 7);
        int m = min_coins(x, k, a, used, &nu), b = bmin(x, k, a);
        assert(m == (b >= INF ? -1 : b));
        if (m > 0) { int s = 0; for (int i = 0; i < nu; i++) s += used[i]; assert(s == a && nu == m); }
        int distinct = 1;                              /* combination counting assumes distinct coin values */
        for (int i = 0; i < k; i++) for (int j = i + 1; j < k; j++) if (x[i] == x[j]) distinct = 0;
        if (distinct) assert(combinations(x, k, a) == bcomb(x, k, 0, a));
        assert(sequences(x, k, a) == bseq(x, k, a));
    }
    printf("coin change DP OK\n");
    return 0;
}
