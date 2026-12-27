/* Example 06: MAXIMUM FLOW and MINIMUM CUT.
 *
 * A directed network with capacities (litres/second in pipes, Mbps on links).
 * How much can flow from source s to sink t per second?
 *   - Ford-Fulkerson idea: while there is an AUGMENTING PATH s -> t with spare
 *     capacity in the RESIDUAL graph, push flow along it. Residual graphs include
 *     reverse edges so earlier choices can be undone.
 *   - EDMONDS-KARP: pick the SHORTEST augmenting path (BFS): O(V E^2).
 *   - DINIC: BFS builds levels, then push many paths at once with DFS: O(V^2 E),
 *     very fast in practice (flow.h).
 * MAX-FLOW MIN-CUT THEOREM: max flow = the smallest total capacity of edges you
 * must cut to separate s from t. The final residual graph shows the cut.
 * Real life: water/oil pipelines, network bandwidth, traffic, and (via reductions)
 * matching, scheduling, image segmentation.
 * Checked: Edmonds-Karp == Dinic == brute-force min cut over all vertex subsets.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "../solutions/flow.h"
#include "../solutions/rnd.h"

#define MAXN 12
long long edmonds_karp(int n, long long cap[][MAXN], int s, int t)
{
    long long r[MAXN][MAXN], total = 0;
    memcpy(r, cap, sizeof r);
    for (;;) {
        int par[MAXN], q[MAXN], h = 0, tl = 0;
        for (int i = 0; i < n; i++) par[i] = -1;
        par[s] = s; q[tl++] = s;
        while (h < tl && par[t] < 0) { int u = q[h++]; for (int v = 0; v < n; v++) if (r[u][v] > 0 && par[v] < 0) { par[v] = u; q[tl++] = v; } }
        if (par[t] < 0) break;                         /* no augmenting path left */
        long long b = (long long)4e18;
        for (int v = t; v != s; v = par[v]) if (r[par[v]][v] < b) b = r[par[v]][v];   /* bottleneck */
        for (int v = t; v != s; v = par[v]) { r[par[v]][v] -= b; r[v][par[v]] += b; }  /* push, add reverse capacity */
        total += b;
    }
    return total;
}

int main(void)
{
    /* classic textbook network: s=0, t=5 */
    long long cap[MAXN][MAXN] = {{0}};
    int ed[][3] = {{0, 1, 16}, {0, 2, 13}, {1, 2, 10}, {2, 1, 4}, {1, 3, 12}, {3, 2, 9}, {2, 4, 14}, {4, 3, 7}, {3, 5, 20}, {4, 5, 4}};
    Flow f;
    flow_init(&f, 6, 10);
    for (int i = 0; i < 10; i++) { cap[ed[i][0]][ed[i][1]] += ed[i][2]; flow_add(&f, ed[i][0], ed[i][1], ed[i][2]); }
    long long a = edmonds_karp(6, cap, 0, 5), b = flow_max(&f, 0, 5);
    printf("max flow = %lld (Edmonds-Karp) = %lld (Dinic); min cut source side:", a, b);
    for (int v = 0; v < 6; v++) if (f.reach[v]) printf(" %d", v);
    printf("\n");
    assert(a == 23 && b == 23);
    flow_free(&f);

    for (int it = 0; it < 2000; it++) {
        int n = rnd(2, 9), m = rnd(0, 25);
        memset(cap, 0, sizeof cap);
        flow_init(&f, n, m);
        for (int k = 0; k < m; k++) { int u = rnd(0, n - 1), v = rnd(0, n - 1), c = rnd(1, 20); if (u == v) continue; cap[u][v] += c; flow_add(&f, u, v, c); }
        int s = 0, t = n - 1;
        long long cut = (long long)4e18;               /* brute force: every set S with s in S, t not in S */
        for (int mask = 0; mask < (1 << n); mask++) {
            if (!(mask & 1) || (mask >> t & 1)) continue;
            long long c = 0;
            for (int u = 0; u < n; u++) for (int v = 0; v < n; v++) if ((mask >> u & 1) && !(mask >> v & 1)) c += cap[u][v];
            if (c < cut) cut = c;
        }
        long long x = edmonds_karp(n, cap, s, t), y = flow_max(&f, s, t);
        assert(x == cut && y == cut);
        long long c = 0;                               /* the reported cut has exactly that capacity */
        for (int u = 0; u < n; u++) for (int v = 0; v < n; v++) if (f.reach[u] && !f.reach[v]) c += cap[u][v];
        assert(c == cut && f.reach[s] && !f.reach[t]);
        flow_free(&f);
    }
    printf("max flow = min cut OK\n");
    return 0;
}
