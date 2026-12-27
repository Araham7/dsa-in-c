/* Problem 14: BOUNDED knapsack: item i may be taken up to cnt[i] times.
 *   (a) naive: treat it as cnt[i] separate 0/1 items      O(W * sum cnt)
 *   (b) BINARY SPLITTING: split cnt into 1, 2, 4, ..., rest - every count 0..cnt
 *       can be made from these pieces exactly once - then plain 0/1 knapsack.
 *       O(W * sum log cnt).
 * Real life: a shop with limited stock of each product and a fixed budget.
 * Both checked against brute force over all count choices.
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

int bounded_naive(const int *w, const int *v, const int *cnt, int n, int W)
{
    int dp[501] = {0};
    for (int i = 0; i < n; i++) for (int t = 0; t < cnt[i]; t++)
        for (int c = W; c >= w[i]; c--) if (dp[c - w[i]] + v[i] > dp[c]) dp[c] = dp[c - w[i]] + v[i];
    return dp[W];
}

int bounded_binary(const int *w, const int *v, const int *cnt, int n, int W)
{
    int dp[501] = {0};
    for (int i = 0; i < n; i++) {
        int left = cnt[i];
        for (int piece = 1; left > 0; piece *= 2) {
            int take = piece < left ? piece : left;    /* pieces 1, 2, 4, ..., remainder */
            left -= take;
            int pw = take * w[i], pv = take * v[i];
            for (int c = W; c >= pw; c--) if (dp[c - pw] + pv > dp[c]) dp[c] = dp[c - pw] + pv;
        }
    }
    return dp[W];
}

static int brute(const int *w, const int *v, const int *cnt, int i, int n, int W)
{
    if (i == n) return 0;
    int best = 0;
    for (int t = 0; t <= cnt[i] && t * w[i] <= W; t++) { int r = t * v[i] + brute(w, v, cnt, i + 1, n, W - t * w[i]); if (r > best) best = r; }
    return best;
}

int main(void)
{
    int w[6], v[6], c[6];
    for (int it = 0; it < 3000; it++) {
        int n = rnd(1, 5), W = rnd(0, 60);
        for (int i = 0; i < n; i++) { w[i] = rnd(1, 12); v[i] = rnd(0, 30); c[i] = rnd(0, 9); }
        int want = brute(w, v, c, 0, n, W);
        assert(bounded_naive(w, v, c, n, W) == want && bounded_binary(w, v, c, n, W) == want);
    }
    printf("p14 OK\n");
    return 0;
}
