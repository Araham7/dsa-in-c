/* Example 05: UNBOUNDED knapsack (har item kitni bhi baar) aur ROD CUTTING.
 *
 * Unbounded: wahi 1-D array, par c UPAR ki taraf jaata hai, isliye dp[c - w] mein pehle se
 * item i ho sakta hai -> use dobara use kiya ja sakta hai.
 *     dp[c] = max(dp[c], dp[c - w[i]] + v[i])     c = w[i] .. W ke liye
 * Rod cutting: lambai n ki rod; lambai L ka tukda price[L] mein bikta hai.
 * Best revenue = unbounded knapsack jahan "weight" = tukde ki lambai, capacity = n:
 *     best[n] = max over L of price[L] + best[n - L]
 * Asli zindagi: steel rods / kapde ko bechne ke liye tukdon mein kaatna; truck ko
 * har type ke jitne chaaho utne boxes se bharna.
 * Brute-force recursion se jaancha gaya.
 */
#include <stdio.h>
#include <assert.h>
#include "../solutions/rnd.h"

int unbounded(const int *w, const int *v, int n, int W)
{
    int dp[201] = {0};
    for (int i = 0; i < n; i++)
        for (int c = w[i]; c <= W; c++)                /* UPAR ki taraf: item i dobara use ho sakta hai */
            if (dp[c - w[i]] + v[i] > dp[c]) dp[c] = dp[c - w[i]] + v[i];
    return dp[W];
}

int rod_cut(const int *price, int n, int *cuts, int *nc)   /* price[1..n] */
{
    int best[101], first[101];
    best[0] = 0;
    for (int len = 1; len <= n; len++) {
        best[len] = -1;
        for (int L = 1; L <= len; L++) if (price[L] + best[len - L] > best[len]) { best[len] = price[L] + best[len - L]; first[len] = L; }
    }
    *nc = 0;
    for (int len = n; len > 0; len -= first[len]) cuts[(*nc)++] = first[len];
    return best[n];
}

/* brute force: har item ki KITNI copies chunni hain (0, 1, 2, ...) */
static int bu(const int *w, const int *v, int i, int n, int W)
{
    if (i == n) return 0;
    int best = 0;
    for (int cnt = 0; cnt * w[i] <= W; cnt++) { int r = cnt * v[i] + bu(w, v, i + 1, n, W - cnt * w[i]); if (r > best) best = r; }
    return best;
}

int main(void)
{
    int price[] = {0, 1, 5, 8, 9, 10, 17, 17, 20}, cuts[16], nc;
    int r = rod_cut(price, 8, cuts, &nc);
    printf("rod of length 8: best revenue %d with pieces", r);
    for (int i = 0; i < nc; i++) printf(" %d", cuts[i]);
    printf("\n");
    assert(r == 22);                                   /* 2 + 6 */
    int w[5], v[5];
    for (int it = 0; it < 2000; it++) {
        int n = rnd(1, 4), W = rnd(0, 25);
        for (int i = 0; i < n; i++) { w[i] = rnd(1, 8); v[i] = rnd(0, 20); }
        assert(unbounded(w, v, n, W) == bu(w, v, 0, n, W));
    }
    printf("unbounded knapsack and rod cutting OK\n");
    return 0;
}
