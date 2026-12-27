/* Problem 23: Currency ARBITRAGE: rates[i][j] = i ki 1 unit ke liye j ki units. Kya
 *             exchanges ka aisa loop hai jo shuru se ZYADA paise ke saath khatam ho?
 *   cycle par rates ka guna > 1   <=>   -log(rate) ka jod < 0
 * isliye yeh weights -log(rate) wale graph mein ek NEGATIVE CYCLE hai.
 * Har currency se weight 0 ke saath jude virtual source se Bellman-Ford
 * (barabar: har dist 0 se shuru) KAHIN bhi negative cycle dhoondhta hai.
 * Floating point: chhota epsilon use karo taaki 1.0000000001 rounding shor nazarandaaz ho.
 * Ek munafe wala cycle bhi nikaalta hai aur check karta hai ki uska guna sach mein 1 se zyada hai.
 */
#include <stdio.h>
#include <math.h>
#include <assert.h>
#include "rnd.h"

#define MAXN 10
#define EPS 1e-12

/* cycle lambai return karta hai (na ho to 0); cycle[] = exchange kram mein currencies */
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
    if (last < 0) return 0;                            /* round n ne kuch nahi badla */
    for (int i = 0; i < n; i++) last = par[last];      /* n kadam peeche chalo: ab pakka cycle PAR */
    int k = 0;
    for (int v = last; ; v = par[v]) { cycle[k++] = v; if (v == last && k > 1) break; }
    k--;                                               /* dohraya start hatao */
    for (int i = 0; i < k / 2; i++) { int t = cycle[i]; cycle[i] = cycle[k - 1 - i]; cycle[k - 1 - i] = t; }   /* parent links ulte chalte hain */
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
        for (int i = 0; i < n; i++) val[i] = rnd(1, 100);   /* "nyaay-sangat" keematein */
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) {
            r[i][j] = i == j ? 1.0 : (rnd(0, 3) ? val[i] / val[j] : 0);   /* 0 = koi exchange offer nahi */
            if (i != j && r[i][j] > 0 && rnd(0, 6) == 0) r[i][j] *= rnd(0, 1) ? 1.05 : 0.9;   /* galat keemat wali jodi */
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
