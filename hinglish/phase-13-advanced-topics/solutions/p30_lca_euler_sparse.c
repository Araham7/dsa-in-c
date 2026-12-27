/* Problem 30: O(n log n) preprocessing ke baad O(1) mein Lowest Common Ancestor queries:
 *   1. EULER TOUR: har baar jab DFS vertex mein ghuse ya usmein laute, use likho
 *      (2n - 1 entries) aur first[v] = uski pehli position yaad rakho
 *   2. LCA(u, v) = first[u] aur first[v] ke beech tour mein MINIMUM DEPTH wala vertex
 *   3. SPARSE TABLE se range-minimum: har query O(1) (do overlapping powers of 2)
 * Saath hi: distance(u, v) = depth[u] + depth[v] - 2 depth[lca].
 * (Phase 10 ne binary lifting use kiya, har query O(log n).) Parents par chadhkar jaancha gaya.
 * Iterative DFS taaki gehre (path jaise) trees stack overflow na karein.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

#define MAXN 5000
#define LOG 14
static int head[MAXN], nxt[2 * MAXN], to[2 * MAXN], ec, par[MAXN], dep[MAXN], first[MAXN];
static int tour[2 * MAXN], tn, sp[LOG][2 * MAXN], lg[2 * MAXN];

static void add_edge(int u, int v) { to[ec] = v; nxt[ec] = head[u]; head[u] = ec++; }
static int better(int a, int b) { return dep[a] < dep[b] ? a : b; }

void preprocess(int n, int root)
{
    static int it[MAXN], st[MAXN];
    int sp_top = 0;
    tn = 0;
    for (int i = 0; i < n; i++) it[i] = head[i];
    par[root] = -1; dep[root] = 0; st[sp_top++] = root; first[root] = 0; tour[tn++] = root;
    while (sp_top) {
        int u = st[sp_top - 1];
        if (it[u] != -1) {
            int v = to[it[u]]; it[u] = nxt[it[u]];
            if (v == par[u]) continue;
            par[v] = u; dep[v] = dep[u] + 1; first[v] = tn; tour[tn++] = v; st[sp_top++] = v;
        } else {
            sp_top--;
            if (sp_top) tour[tn++] = st[sp_top - 1];   /* parent mein wapas */
        }
    }
    lg[1] = 0;
    for (int i = 2; i <= tn; i++) lg[i] = lg[i / 2] + 1;
    for (int i = 0; i < tn; i++) sp[0][i] = tour[i];
    for (int k = 1; (1 << k) <= tn; k++)
        for (int i = 0; i + (1 << k) <= tn; i++) sp[k][i] = better(sp[k - 1][i], sp[k - 1][i + (1 << (k - 1))]);
}
int lca(int u, int v)
{
    int l = first[u], r = first[v];
    if (l > r) { int t = l; l = r; r = t; }
    int k = lg[r - l + 1];
    return better(sp[k][l], sp[k][r - (1 << k) + 1]);
}

int main(void)
{
    for (int it = 0; it < 40; it++) {
        int n = rnd(1, MAXN), shape = rnd(0, 2);
        ec = 0;
        for (int i = 0; i < n; i++) head[i] = -1;
        for (int v = 1; v < n; v++) {
            int p = shape == 0 ? rnd(0, v - 1) : shape == 1 ? v - 1 : rnd(v > 3 ? v - 3 : 0, v - 1);   /* random / path / gehra */
            add_edge(p, v); add_edge(v, p);
        }
        int root = rnd(0, n - 1);
        preprocess(n, root);
        assert(tn == 2 * n - 1);
        for (int q = 0; q < 2000; q++) {
            int u = rnd(0, n - 1), v = rnd(0, n - 1), a = u, b = v;
            while (dep[a] > dep[b]) a = par[a];
            while (dep[b] > dep[a]) b = par[b];
            while (a != b) { a = par[a]; b = par[b]; }
            assert(lca(u, v) == a);
        }
    }
    printf("p30 OK\n");
    return 0;
}
