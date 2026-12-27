/* উদাহরণ 04: 0/1 KNAPSACK - সবচেয়ে গুরুত্বপূর্ণ DP pattern।
 *
 * n-টি item (weight w[i], value v[i]), bag capacity W, প্রতিটি item সর্বোচ্চ একবার।
 * STATE      dp[i][c] = capacity c-তে প্রথম i-টি item ব্যবহার করে সেরা মান
 * TRANSITION dp[i][c] = max( dp[i-1][c],                      item i বাদ দাও
 *                            dp[i-1][c - w[i]] + v[i] )       item i নাও (যদি ধরে)
 * BASE       dp[0][c] = 0
 * O(n W) সময়। লক্ষ করো: এটি "pseudo-polynomial" - এটি সংখ্যা W-এর ওপর নির্ভর করে,
 * তার অঙ্কের সংখ্যার ওপর নয়।
 * SPACE: একটি row যথেষ্ট যদি c নিচের দিকে যায় (c = W .. w[i]), যাতে dp[c - w[i]]-এ এখনও
 * আগের row-এর মান থাকে। ওপরে গেলে item i দুবার ব্যবহৃত হবে (= unbounded)।
 * RECONSTRUCTION: 2-D table-এ উল্টো চলো: যদি dp[i][c] != dp[i-1][c], item i নেওয়া হয়েছিল।
 * বাস্তব জীবন: 7 kg সীমার cabin bag গোছানো; budget-এর মধ্যে project বাছা।
 * সব subset-এ brute force দিয়ে যাচাই।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "../solutions/rnd.h"

#define MAXN 30
#define MAXW 200
static int T[MAXN + 1][MAXW + 1];

int knap_2d(const int *w, const int *v, int n, int W, int *taken, int *nt)
{
    for (int c = 0; c <= W; c++) T[0][c] = 0;
    for (int i = 1; i <= n; i++)
        for (int c = 0; c <= W; c++) {
            T[i][c] = T[i - 1][c];                                          /* বাদ দাও */
            if (w[i - 1] <= c && T[i - 1][c - w[i - 1]] + v[i - 1] > T[i][c]) T[i][c] = T[i - 1][c - w[i - 1]] + v[i - 1];   /* নাও */
        }
    *nt = 0;
    for (int i = n, c = W; i > 0; i--) if (T[i][c] != T[i - 1][c]) { taken[(*nt)++] = i - 1; c -= w[i - 1]; }
    return T[n][W];
}

int knap_1d(const int *w, const int *v, int n, int W)
{
    int dp[MAXW + 1] = {0};
    for (int i = 0; i < n; i++)
        for (int c = W; c >= w[i]; c--)                /* নিচের দিকে: প্রতিটি item সর্বোচ্চ একবার */
            if (dp[c - w[i]] + v[i] > dp[c]) dp[c] = dp[c - w[i]] + v[i];
    return dp[W];
}

int main(void)
{
    int w[] = {1, 3, 4, 5}, v[] = {1, 4, 5, 7}, tk[MAXN], nt;
    assert(knap_2d(w, v, 4, 7, tk, &nt) == 9 && knap_1d(w, v, 4, 7) == 9);   /* weight 3 আর 4-এর item */
    printf("bag 7 kg: best value 9 using items");
    for (int i = 0; i < nt; i++) printf(" #%d(w%d,v%d)", tk[i], w[tk[i]], v[tk[i]]);
    printf("\n");
    int x[16], y[16];
    for (int it = 0; it < 2000; it++) {
        int n = rnd(0, 14), W = rnd(0, 60);
        for (int i = 0; i < n; i++) { x[i] = rnd(1, 20); y[i] = rnd(0, 50); }
        int best = 0;
        for (int mask = 0; mask < (1 << n); mask++) {
            int sw = 0, sv = 0;
            for (int i = 0; i < n; i++) if (mask >> i & 1) { sw += x[i]; sv += y[i]; }
            if (sw <= W && sv > best) best = sv;
        }
        int got = knap_2d(x, y, n, W, tk, &nt);
        assert(got == best && knap_1d(x, y, n, W) == best);
        int sw = 0, sv = 0;
        for (int i = 0; i < nt; i++) { sw += x[tk[i]]; sv += y[tk[i]]; }
        assert(sw <= W && sv == best);                 /* পুনর্গঠিত item set সত্যিই এটি অর্জন করে */
    }
    printf("0/1 knapsack OK\n");
    return 0;
}
