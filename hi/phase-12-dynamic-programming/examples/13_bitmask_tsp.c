/* उदाहरण 13: BITMASK DP - Travelling Salesman Problem (Held-Karp)।
 *
 * n cities, distance matrix d। City 0 से शुरू, हर city ठीक एक बार visit करें,
 * 0 पर लौटें, न्यूनतम कुल distance।
 * Brute force (n-1)! orders आज़माता है: 15 cities = 87 billion।
 * STATE      dp[mask][v] = सबसे छोटा path जो 0 से शुरू होता है, ठीक 'mask' (एक bitmask) की
 *            cities visit करता है, और v पर ख़त्म होता है
 * TRANSITION dp[mask | 1<<u][u] = min(dp[mask][v] + d[v][u])   u के लिए जो mask में नहीं
 * ANSWER     v पर dp[full][v] + d[v][0] का min
 * O(2^n * n^2): n = 15 -> ~7 million steps। अब भी exponential, पर बहुत बेहतर।
 * असल ज़िंदगी: delivery van का route, PCB drilling machine का path, n sites पर जाता
 * technician।
 * सभी permutations (n <= 8) पर brute force से जाँचा। Tour भी दोबारा बनाता है।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

#define MAXN 16
#define INF (1LL << 60)
static long long dp[1 << MAXN][MAXN];
static int par[1 << MAXN][MAXN];

long long tsp(int n, long long d[][MAXN], int *tour)
{
    int full = (1 << n) - 1;
    for (int m = 0; m <= full; m++) for (int v = 0; v < n; v++) dp[m][v] = INF;
    dp[1][0] = 0;                                      /* सिर्फ़ city 0 visit हुई, 0 पर खड़े */
    for (int mask = 1; mask <= full; mask++) {
        if (!(mask & 1)) continue;                     /* हर path में start है */
        for (int v = 0; v < n; v++) {
            if (dp[mask][v] == INF) continue;
            for (int u = 0; u < n; u++) {
                if (mask >> u & 1) continue;
                long long c = dp[mask][v] + d[v][u];
                if (c < dp[mask | 1 << u][u]) { dp[mask | 1 << u][u] = c; par[mask | 1 << u][u] = v; }
            }
        }
    }
    long long best = INF; int last = 0;
    for (int v = 0; v < n; v++) if (dp[full][v] + d[v][0] < best) { best = dp[full][v] + d[v][0]; last = v; }
    if (n == 1) best = 0;
    for (int k = n - 1, mask = full, v = last; k >= 0; k--) { tour[k] = v; int pv = par[mask][v]; mask ^= 1 << v; v = pv; }   /* दोबारा बनाएँ */
    return best;
}

static long long bbest;
static void perm(int *p, int k, int n, long long d[][MAXN])
{
    if (k == n) { long long c = 0; for (int i = 0; i < n; i++) c += d[p[i]][p[(i + 1) % n]]; if (c < bbest) bbest = c; return; }
    for (int i = k; i < n; i++) { int t = p[k]; p[k] = p[i]; p[i] = t; perm(p, k + 1, n, d); t = p[k]; p[k] = p[i]; p[i] = t; }
}

int main(void)
{
    static long long d[MAXN][MAXN];
    int tour[MAXN], p[MAXN];
    for (int it = 0; it < 300; it++) {
        int n = rnd(1, 8);
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) d[i][j] = i == j ? 0 : rnd(1, 50);
        long long got = tsp(n, d, tour);
        for (int i = 0; i < n; i++) p[i] = i;
        bbest = INF;
        if (n == 1) bbest = 0; else perm(p, 1, n, d);  /* city 0 पहले fix करें */
        assert(got == bbest);
        long long c = 0;                               /* दोबारा बने tour की cost सच में उतनी है */
        for (int i = 0; i < n; i++) c += d[tour[i]][tour[(i + 1) % n]];
        assert(tour[0] == 0 && (n == 1 || c == got));
    }
    int n = 15;
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) d[i][j] = i == j ? 0 : rnd(1, 100);
    printf("15-city tour: shortest length %lld (Held-Karp, ~7 million steps)\n", tsp(n, d, tour));
    return 0;
}
