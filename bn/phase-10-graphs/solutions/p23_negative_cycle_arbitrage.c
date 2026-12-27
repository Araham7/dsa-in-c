/* সমস্যা 23: Currency ARBITRAGE: rates[i][j] = i-এর 1 unit-এ j-এর unit। এমন কি
 *             বিনিময়ের loop আছে যা শুরুর চেয়ে বেশি টাকায় শেষ হয়?
 *   cycle-এ rate-এর গুণফল > 1   <=>   -log(rate)-এর যোগফল < 0
 * তাই এটি weight -log(rate)-এর graph-এ একটি ঋণাত্মক CYCLE।
 * প্রতিটি currency-তে weight 0-এ যুক্ত virtual source থেকে Bellman-Ford
 * (সমতুল্য: প্রতিটি dist 0 থেকে শুরু) যেকোনো জায়গায় ঋণাত্মক cycle খোঁজে।
 * Floating point: ছোট epsilon ব্যবহার করো যাতে 1.0000000001 rounding গোলমাল উপেক্ষিত হয়।
 * একটি লাভজনক cycle বের করে আর যাচাই করে তার গুণফল সত্যিই 1-এর বেশি।
 */
#include <stdio.h>
#include <math.h>
#include <assert.h>
#include "rnd.h"

#define MAXN 10
#define EPS 1e-12

/* cycle দৈর্ঘ্য ফেরত দেয় (না থাকলে 0); cycle[] = বিনিময় ক্রমে currency */
int arbitrage(int n, double r[][MAXN], int *cycle)
{
    double dist[MAXN];
    int par[MAXN], last = -1;
    for (int i = 0; i < n; i++) { dist[i] = 0; par[i] = -1; }   /* virtual source */
    for (int round = 0; round < n; round++) {
        last = -1;
        for (int u = 0; u < n; u++) for (int v = 0; v < n; v++) {
            if (r[u][v] <= 0) continue;
            double w = -log(r[u][v]);
            if (dist[u] + w < dist[v] - EPS) { dist[v] = dist[u] + w; par[v] = u; last = v; }
        }
    }
    if (last < 0) return 0;                            /* round n কিছু বদলায়নি */
    for (int i = 0; i < n; i++) last = par[last];      /* n ধাপ পেছনে যাও: এখন নিশ্চিত cycle-এ */
    int k = 0;
    for (int v = last; ; v = par[v]) { cycle[k++] = v; if (v == last && k > 1) break; }
    k--;                                               /* পুনরাবৃত্ত start সরাও */
    for (int i = 0; i < k / 2; i++) { int t = cycle[i]; cycle[i] = cycle[k - 1 - i]; cycle[k - 1 - i] = t; }   /* parent link উল্টো দিকে চলে */
    return k;
}

static int best_found;
static void brute(int n, double r[][MAXN], int start, int u, double prod, int depth, char *used)
{
    if (best_found) return;
    for (int v = 0; v < n; v++) {
        if (r[u][v] <= 0) continue;
        if (v == start && prod * r[u][v] > 1 + 1e-9) { best_found = 1; return; }
        if (!used[v] && depth < n) { used[v] = 1; brute(n, r, start, v, prod * r[u][v], depth + 1, used); used[v] = 0; }
    }
}

int main(void)
{
    double r[MAXN][MAXN];
    int cyc[MAXN + 1];
    for (int it = 0; it < 3000; it++) {
        int n = rnd(2, 6);
        double val[MAXN];
        for (int i = 0; i < n; i++) val[i] = rnd(1, 100);   /* "ন্যায্য" দাম */
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) {
            r[i][j] = i == j ? 1.0 : (rnd(0, 3) ? val[i] / val[j] : 0);   /* 0 = কোনো বিনিময় নেই */
            if (i != j && r[i][j] > 0 && rnd(0, 6) == 0) r[i][j] *= rnd(0, 1) ? 1.05 : 0.9;   /* ভুল দামের জোড়া */
        }
        best_found = 0;
        for (int s = 0; s < n && !best_found; s++) { char used[MAXN] = {0}; used[s] = 1; brute(n, r, s, s, 1.0, 1, used); }
        int k = arbitrage(n, r, cyc);
        assert((k > 0) == best_found);
        if (k) {
            double prod = 1;
            for (int i = 0; i < k; i++) { assert(r[cyc[i]][cyc[(i + 1) % k]] > 0); prod *= r[cyc[i]][cyc[(i + 1) % k]]; }
            assert(prod > 1 + 1e-9);
        }
    }
    printf("p23 OK\n");
    return 0;
}
