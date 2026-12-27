/* Problem 13: Two counting questions with the SAME coins - spot the difference:
 *   (a) Coin change II: number of COMBINATIONS that make 'amount' (order ignored)
 *   (b) Combination sum IV: number of ORDERED sequences that sum to 'target'
 *   coins {1,2,3}, 4:  (a) 4   {1111, 112, 13, 22}     (b) 7
 * (a) coins in the OUTER loop, (b) amounts in the OUTER loop (see README §7).
 * Results can be huge -> mod 1e9+7.
 * Checked against brute-force recursion.
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

#define MOD 1000000007LL

long long combos(const int *c, int k, int amount)
{
    long long dp[1001] = {0};
    dp[0] = 1;
    for (int i = 0; i < k; i++) for (int a = c[i]; a <= amount; a++) dp[a] = (dp[a] + dp[a - c[i]]) % MOD;
    return dp[amount];
}

long long ordered(const int *c, int k, int target)
{
    long long dp[1001] = {0};
    dp[0] = 1;
    for (int a = 1; a <= target; a++) for (int i = 0; i < k; i++) if (c[i] <= a) dp[a] = (dp[a] + dp[a - c[i]]) % MOD;
    return dp[target];
}

static long long bc(const int *c, int k, int i, int a) { if (!a) return 1; if (i == k) return 0; long long r = 0; for (int t = 0; t * c[i] <= a; t++) r += bc(c, k, i + 1, a - t * c[i]); return r; }
static long long bo(const int *c, int k, int a) { if (!a) return 1; long long r = 0; for (int i = 0; i < k; i++) if (c[i] <= a) r += bo(c, k, a - c[i]); return r; }

int main(void)
{
    int c[] = {1, 2, 3};
    assert(combos(c, 3, 4) == 4 && ordered(c, 3, 4) == 7);
    int x[4];
    for (int it = 0; it < 3000; it++) {
        int k = rnd(1, 4), a = rnd(0, 18), ok = 1;
        for (int i = 0; i < k; i++) x[i] = rnd(1, 6);
        for (int i = 0; i < k; i++) for (int j = i + 1; j < k; j++) if (x[i] == x[j]) ok = 0;
        if (!ok) continue;                             /* distinct coin values */
        assert(combos(x, k, a) == bc(x, k, 0, a) && ordered(x, k, a) == bo(x, k, a));
    }
    printf("p13 OK\n");
    return 0;
}
