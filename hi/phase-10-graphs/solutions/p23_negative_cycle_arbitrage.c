/* प्रश्न 23: Currency ARBITRAGE: rates[i][j] = i की 1 unit के लिए j की units। क्या
 *             exchanges का ऐसा loop है जो शुरू से ज़्यादा पैसे के साथ ख़त्म हो?
 *   cycle पर rates का गुणनफल > 1   <=>   -log(rate) का योग < 0
 * इसलिए यह weights -log(rate) वाले graph में एक ऋणात्मक CYCLE है।
 * हर currency से weight 0 के साथ जुड़े virtual source से Bellman-Ford
 * (बराबर: हर dist 0 से शुरू) कहीं भी ऋणात्मक cycle खोजता है।
 * Floating point: छोटा epsilon इस्तेमाल करें ताकि 1.0000000001 rounding शोर अनदेखा हो।
 * एक मुनाफ़े वाला cycle भी निकालता है और जाँचता है कि उसका गुणनफल सच में 1 से ज़्यादा है।
 */
#include <stdio.h>
#include <math.h>
#include <assert.h>
#include "rnd.h"

#define MAXN 10
#define EPS 1e-12

/* cycle लंबाई लौटाता है (न हो तो 0); cycle[] = exchange क्रम में currencies */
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
    if (last < 0) return 0;                            /* round n ने कुछ नहीं बदला */
    for (int i = 0; i < n; i++) last = par[last];      /* n कदम पीछे चलें: अब पक्का cycle पर */
    int k = 0;
    for (int v = last; ; v = par[v]) { cycle[k++] = v; if (v == last && k > 1) break; }
    k--;                                               /* दोहराया start हटाएँ */
    for (int i = 0; i < k / 2; i++) { int t = cycle[i]; cycle[i] = cycle[k - 1 - i]; cycle[k - 1 - i] = t; }   /* parent links उल्टे चलते हैं */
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
        for (int i = 0; i < n; i++) val[i] = rnd(1, 100);   /* "न्यायसंगत" कीमतें */
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) {
            r[i][j] = i == j ? 1.0 : (rnd(0, 3) ? val[i] / val[j] : 0);   /* 0 = कोई exchange offer नहीं */
            if (i != j && r[i][j] > 0 && rnd(0, 6) == 0) r[i][j] *= rnd(0, 1) ? 1.05 : 0.9;   /* ग़लत कीमत वाली जोड़ी */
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
