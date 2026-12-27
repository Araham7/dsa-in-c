/* Problem 23: Currency ARBITRAGE: rates[i][j] = units of j for 1 unit of i. Is
 *             there a loop of exchanges that ends with MORE money than it started?
 *   product of rates around a cycle > 1   <=>   sum of -log(rate) < 0
 * so it's a NEGATIVE CYCLE in the graph with weights -log(rate).
 * Bellman-Ford from a virtual source connected to every currency with weight 0
 * (equivalently: start every dist at 0) finds a negative cycle ANYWHERE.
 * Floating point: use a small epsilon so 1.0000000001 rounding noise is ignored.
 * Also extracts one profitable cycle and checks its product really exceeds 1.
 */
#include <stdio.h>
#include <math.h>
#include <assert.h>
#include "rnd.h"

#define MAXN 10
#define EPS 1e-12

/* returns cycle length (0 if none); cycle[] = currencies in exchange order */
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
    if (last < 0) return 0;                            /* round n changed nothing */
    for (int i = 0; i < n; i++) last = par[last];      /* walk back n steps: now surely ON the cycle */
    int k = 0;
    for (int v = last; ; v = par[v]) { cycle[k++] = v; if (v == last && k > 1) break; }
    k--;                                               /* drop the repeated start */
    for (int i = 0; i < k / 2; i++) { int t = cycle[i]; cycle[i] = cycle[k - 1 - i]; cycle[k - 1 - i] = t; }   /* parent links run backwards */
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
        for (int i = 0; i < n; i++) val[i] = rnd(1, 100);   /* "fair" prices */
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) {
            r[i][j] = i == j ? 1.0 : (rnd(0, 3) ? val[i] / val[j] : 0);   /* 0 = no exchange offered */
            if (i != j && r[i][j] > 0 && rnd(0, 6) == 0) r[i][j] *= rnd(0, 1) ? 1.05 : 0.9;   /* a mispriced pair */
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
