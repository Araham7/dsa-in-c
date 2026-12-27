/* Problem 10: Max flow with MANY sources and MANY sinks (e.g. several water tanks
 *             feeding several towns). Trick: add a SUPER SOURCE S with an infinite
 *             edge to every source and a SUPER SINK T with an infinite edge from every
 *             sink, then run one ordinary max flow S -> T.
 * Three independent answers must agree:
 *   - Dinic (flow.h)
 *   - Edmonds-Karp (BFS shortest augmenting path, adjacency matrix, written here)
 *   - brute force MIN CUT over every vertex subset (max-flow min-cut theorem)
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "flow.h"
#include "rnd.h"

#define N 12
#define INF (1LL << 40)

long long edmonds_karp(long long c[N][N], int n, int s, int t)
{
    long long r[N][N], total = 0;
    memcpy(r, c, sizeof r);
    for (;;) {
        int par[N], q[N], h = 0, tl = 0;
        for (int i = 0; i < n; i++) par[i] = -1;
        par[s] = s; q[tl++] = s;
        while (h < tl && par[t] < 0) { int u = q[h++]; for (int v = 0; v < n; v++) if (par[v] < 0 && r[u][v] > 0) { par[v] = u; q[tl++] = v; } }
        if (par[t] < 0) return total;
        long long b = INF;
        for (int v = t; v != s; v = par[v]) if (r[par[v]][v] < b) b = r[par[v]][v];   /* bottleneck */
        for (int v = t; v != s; v = par[v]) { r[par[v]][v] -= b; r[v][par[v]] += b; }
        total += b;
    }
}

long long brute_min_cut(long long c[N][N], int n, int s, int t)
{
    long long best = INF * N;
    for (int mask = 0; mask < (1 << n); mask++) {
        if (!(mask >> s & 1) || (mask >> t & 1)) continue;   /* s inside, t outside */
        long long cut = 0;
        for (int u = 0; u < n; u++) for (int v = 0; v < n; v++) if ((mask >> u & 1) && !(mask >> v & 1)) cut += c[u][v];
        if (cut < best) best = cut;
    }
    return best;
}

int main(void)
{
    for (int it = 0; it < 1500; it++) {
        int n = rnd(2, 8), S = n, T = n + 1, V = n + 2;
        long long c[N][N] = {{0}};
        Flow f;
        flow_init(&f, V, n * n + 2 * n);
        for (int e = rnd(0, n * 3); e > 0; e--) {
            int u = rnd(0, n - 1), v = rnd(0, n - 1), w = rnd(1, 20);
            if (u == v) continue;
            c[u][v] += w; flow_add(&f, u, v, w);
        }
        int ns = rnd(1, 2), nt = rnd(1, 2), used[N] = {0};
        for (int i = 0; i < ns; i++) { int x = rnd(0, n - 1); if (used[x]) continue; used[x] = 1; c[S][x] = INF; flow_add(&f, S, x, INF); }
        for (int i = 0; i < nt; i++) { int x = rnd(0, n - 1); if (used[x]) continue; used[x] = 2; c[x][T] = INF; flow_add(&f, x, T, INF); }
        long long a = flow_max(&f, S, T), b = edmonds_karp(c, V, S, T), m = brute_min_cut(c, V, S, T);
        assert(a == b && b == m);
        long long cut = 0;                             /* the reach[] side is a minimum cut too */
        for (int u = 0; u < V; u++) for (int v = 0; v < V; v++) if (f.reach[u] && !f.reach[v]) cut += c[u][v];
        assert(cut == a);
        flow_free(&f);
    }
    printf("p10 OK\n");
    return 0;
}
