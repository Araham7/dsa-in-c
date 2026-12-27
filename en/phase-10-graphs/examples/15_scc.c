/* Example 15: STRONGLY CONNECTED COMPONENTS (SCC) of a directed graph:
 *             maximal groups where every vertex can reach every other.
 *
 * (a) KOSARAJU: 1) DFS, record vertices by finish time.
 *               2) Reverse all edges.
 *               3) DFS on the reversed graph in DECREASING finish time;
 *                  each DFS tree is one SCC.
 * (b) TARJAN (one DFS): low[u] = smallest discovery time reachable from u's
 *     subtree using at most one back edge to a vertex still on the stack.
 *     If low[u] == tin[u], u is the root of an SCC: pop the stack down to u.
 * Shrinking every SCC to one vertex gives a DAG ("condensation").
 * Real life: groups of web pages that all link to each other; circular
 * dependencies between software modules; "which cities can reach each other in a
 * one-way road network".
 * Checked: both agree with "u, v in the same SCC <=> reach[u][v] && reach[v][u]".
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/graph.h"

/* ---------- Kosaraju ---------- */
static void dfs1(const Graph *g, int u, char *seen, int *order, int *k)
{
    seen[u] = 1;
    for (int e = g->head[u]; e != -1; e = g->next[e]) if (!seen[g->to[e]]) dfs1(g, g->to[e], seen, order, k);
    order[(*k)++] = u;                                 /* finished */
}
static void dfs2(const Graph *r, int u, int *comp, int c)
{
    comp[u] = c;
    for (int e = r->head[u]; e != -1; e = r->next[e]) if (comp[r->to[e]] < 0) dfs2(r, r->to[e], comp, c);
}
int kosaraju(const Graph *g, int *comp)
{
    int n = g->n, k = 0, c = 0, *order = malloc(n * sizeof(int));
    char *seen = calloc(n, 1);
    for (int u = 0; u < n; u++) if (!seen[u]) dfs1(g, u, seen, order, &k);
    Graph r;
    g_init(&r, n, g->m);
    for (int u = 0; u < n; u++) for (int e = g->head[u]; e != -1; e = g->next[e]) g_add(&r, g->to[e], u, 1);   /* reversed */
    for (int i = 0; i < n; i++) comp[i] = -1;
    for (int i = n - 1; i >= 0; i--) if (comp[order[i]] < 0) dfs2(&r, order[i], comp, c++);
    free(order); free(seen); g_free(&r);
    return c;
}

/* ---------- Tarjan ---------- */
static int *tin, *low, *stk, top, timer, ncomp;
static char *on;
static void tarjan_dfs(const Graph *g, int u, int *comp)
{
    tin[u] = low[u] = timer++;
    stk[top++] = u; on[u] = 1;
    for (int e = g->head[u]; e != -1; e = g->next[e]) {
        int v = g->to[e];
        if (tin[v] < 0) { tarjan_dfs(g, v, comp); if (low[v] < low[u]) low[u] = low[v]; }
        else if (on[v] && tin[v] < low[u]) low[u] = tin[v];   /* back edge into the current stack */
    }
    if (low[u] == tin[u]) {                            /* u is an SCC root */
        int v;
        do { v = stk[--top]; on[v] = 0; comp[v] = ncomp; } while (v != u);
        ncomp++;
    }
}
int tarjan(const Graph *g, int *comp)
{
    int n = g->n;
    tin = malloc(n * sizeof(int)); low = malloc(n * sizeof(int)); stk = malloc(n * sizeof(int)); on = calloc(n, 1);
    for (int i = 0; i < n; i++) tin[i] = -1;
    top = timer = ncomp = 0;
    for (int u = 0; u < n; u++) if (tin[u] < 0) tarjan_dfs(g, u, comp);
    free(tin); free(low); free(stk); free(on);
    return ncomp;
}

int main(void)
{
    static char reach[40][40];
    for (int it = 0; it < 500; it++) {
        int n = rnd(1, 40), m = rnd(0, 70);
        Graph g;
        g_random(&g, n, m, 1, 0, 1, 1);
        int a[40], b[40];
        int ka = kosaraju(&g, a), kb = tarjan(&g, b);
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) reach[i][j] = i == j;
        for (int u = 0; u < n; u++) for (int e = g.head[u]; e != -1; e = g.next[e]) reach[u][g.to[e]] = 1;
        for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) if (reach[i][k]) for (int j = 0; j < n; j++) if (reach[k][j]) reach[i][j] = 1;
        assert(ka == kb);
        for (int u = 0; u < n; u++) for (int v = 0; v < n; v++) {
            int same = reach[u][v] && reach[v][u];
            assert((a[u] == a[v]) == same && (b[u] == b[v]) == same);
        }
        g_free(&g);
    }
    printf("SCC (Kosaraju and Tarjan) OK\n");
    return 0;
}
