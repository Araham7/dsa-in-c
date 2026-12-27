/* प्रश्न 38: Undirected (multi)graph का GLOBAL minimum cut: सबसे कम edges जिन्हें
 *             हटाने से graph दो हिस्सों में बँट जाता है (network reliability)।
 * KARGER का randomised contraction: एक random edge चुनें, उसके दोनों ends merge करें (एक DSU),
 * जब तक 2 super-vertices न बचें दोहराएँ; उनके बीच के edges एक cut बनाते हैं।
 * एक run minimum cut को probability >= 2 / (n (n-1)) से खोजता है, इसलिए
 * ~ n^2 ln n बार दोहराएँ और best रखें - चूकने का chance बहुत छोटा हो जाता है।
 * Implementation: हर run में edge list एक बार shuffle करें और उस क्रम में contract करें
 * (बचे random edges चुनने जैसा ही distribution)।
 * सभी 2^(n-1) vertex splits पर brute force से जाँचा गया।
 */
#include <stdio.h>
#include <math.h>
#include <assert.h>
#include "rnd.h"

static int par[16];
static int find(int x) { while (par[x] != x) x = par[x] = par[par[x]]; return x; }

int karger_once(int n, int (*e)[2], int m)
{
    int order[200];
    for (int i = 0; i < m; i++) order[i] = i;
    for (int i = m - 1; i > 0; i--) { int j = rnd(0, i), t = order[i]; order[i] = order[j]; order[j] = t; }
    for (int i = 0; i < n; i++) par[i] = i;
    int comps = n;
    for (int i = 0; i < m && comps > 2; i++) {
        int a = find(e[order[i]][0]), b = find(e[order[i]][1]);
        if (a != b) { par[a] = b; comps--; }
    }
    int cut = 0;
    for (int i = 0; i < m; i++) cut += find(e[i][0]) != find(e[i][1]);
    return cut;
}

int karger(int n, int (*e)[2], int m)
{
    int runs = (int)(n * n * log((double)n + 1)) + 10, best = 1 << 30;
    for (int r = 0; r < runs; r++) { int c = karger_once(n, e, m); if (c < best) best = c; }
    return best;
}

int main(void)
{
    int e[200][2];
    for (int it = 0; it < 300; it++) {
        int n = rnd(2, 10), m = 0;
        for (int v = 1; v < n; v++) { e[m][0] = v; e[m][1] = rnd(0, v - 1); m++; }   /* spanning tree: connected */
        for (int k = rnd(0, 3 * n); k > 0; k--) { int u = rnd(0, n - 1), v = rnd(0, n - 1); if (u != v) { e[m][0] = u; e[m][1] = v; m++; } }
        int want = 1 << 30;
        for (int mask = 1; mask < (1 << (n - 1)); mask++) {   /* vertex n-1 हमेशा "0" side पर */
            int c = 0;
            for (int i = 0; i < m; i++) c += (mask >> e[i][0] & 1) != (mask >> e[i][1] & 1);
            if (c < want) want = c;
        }
        assert(karger(n, e, m) == want);
    }
    printf("p38 OK\n");
    return 0;
}
