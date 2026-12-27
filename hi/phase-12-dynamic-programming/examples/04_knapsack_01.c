/* उदाहरण 04: 0/1 KNAPSACK - सबसे ज़रूरी DP pattern।
 *
 * n items (weight w[i], value v[i]), bag capacity W, हर item अधिकतम एक बार लिया।
 * STATE      dp[i][c] = capacity c के साथ पहले i items इस्तेमाल करके best मान
 * TRANSITION dp[i][c] = max( dp[i-1][c],                      item i छोड़ें
 *                            dp[i-1][c - w[i]] + v[i] )       item i लें (अगर fit हो)
 * BASE       dp[0][c] = 0
 * O(n W) समय। ध्यान दें: यह "pseudo-polynomial" है - यह संख्या W पर निर्भर करता है,
 * उसके अंकों की संख्या पर नहीं।
 * SPACE: एक row काफ़ी है अगर c नीचे की ओर जाए (c = W .. w[i]), ताकि dp[c - w[i]] में अब भी
 * पिछली row का मान हो। ऊपर जाने से item i दो बार इस्तेमाल होगा (= unbounded)।
 * RECONSTRUCTION: 2-D table पर उल्टा चलें: अगर dp[i][c] != dp[i-1][c], item i लिया गया था।
 * असल ज़िंदगी: 7 kg limit वाला cabin bag pack करना; budget के अंदर projects चुनना।
 * सभी subsets पर brute force से जाँचा गया।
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
            T[i][c] = T[i - 1][c];                                          /* छोड़ें */
            if (w[i - 1] <= c && T[i - 1][c - w[i - 1]] + v[i - 1] > T[i][c]) T[i][c] = T[i - 1][c - w[i - 1]] + v[i - 1];   /* लें */
        }
    *nt = 0;
    for (int i = n, c = W; i > 0; i--) if (T[i][c] != T[i - 1][c]) { taken[(*nt)++] = i - 1; c -= w[i - 1]; }
    return T[n][W];
}

int knap_1d(const int *w, const int *v, int n, int W)
{
    int dp[MAXW + 1] = {0};
    for (int i = 0; i < n; i++)
        for (int c = W; c >= w[i]; c--)                /* नीचे की ओर: हर item अधिकतम एक बार */
            if (dp[c - w[i]] + v[i] > dp[c]) dp[c] = dp[c - w[i]] + v[i];
    return dp[W];
}

int main(void)
{
    int w[] = {1, 3, 4, 5}, v[] = {1, 4, 5, 7}, tk[MAXN], nt;
    assert(knap_2d(w, v, 4, 7, tk, &nt) == 9 && knap_1d(w, v, 4, 7) == 9);   /* weight 3 और 4 के items */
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
        assert(sw <= W && sv == best);                 /* दोबारा बना item set सच में इसे हासिल करता है */
    }
    printf("0/1 knapsack OK\n");
    return 0;
}
