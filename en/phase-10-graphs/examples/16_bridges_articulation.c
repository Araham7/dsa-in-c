/* Example 16: BRIDGES and ARTICULATION POINTS of an undirected graph.
 *   bridge             = an edge whose removal disconnects the graph
 *   articulation point = a vertex whose removal disconnects the graph
 * One DFS (Tarjan's low-link): tin[u] = discovery time,
 *   low[u] = smallest tin reachable from u's DFS subtree using ONE back edge.
 *   tree edge u-v is a BRIDGE           iff low[v] >  tin[u]   (v's subtree can't climb above v)
 *   u (not root) is an ARTICULATION pt  iff some child v has low[v] >= tin[u]
 *   the root is an articulation point   iff it has 2+ DFS children
 * Skip the edge we came by using the EDGE ID (e ^ 1), so parallel edges work.
 * Real life: single points of failure in a power grid, a computer network, or a
 * road map ("if this bridge collapses, the town is cut off").
 * Checked by brute force: remove each edge / vertex and count components.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/graph.h"

static int *tin, *low, timer;
static char *is_bridge, *is_art;

static void dfs(const Graph *g, int u, int in_edge)
{
    tin[u] = low[u] = timer++;
    int children = 0;
    for (int e = g->head[u]; e != -1; e = g->next[e]) {
        if ((e ^ 1) == in_edge) continue;              /* don't go back along the same edge */
        int v = g->to[e];
        if (tin[v] >= 0) { if (tin[v] < low[u]) low[u] = tin[v]; continue; }   /* back edge */
        dfs(g, v, e);
        children++;
        if (low[v] < low[u]) low[u] = low[v];
        if (low[v] > tin[u]) is_bridge[e / 2] = 1;
        if (in_edge != -1 && low[v] >= tin[u]) is_art[u] = 1;
    }
    if (in_edge == -1 && children >= 2) is_art[u] = 1;
}

void find_cut(const Graph *g)
{
    int n = g->n;
    tin = malloc(n * sizeof(int)); low = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) tin[i] = -1;
    timer = 0;
    for (int u = 0; u < n; u++) if (tin[u] < 0) dfs(g, u, -1);
    free(tin); free(low);
}

static int components(const Graph *g, int skip_edge, int skip_vertex)
{
    int n = g->n, c = 0, *st = malloc((g->m + 1) * sizeof(int));
    char *seen = calloc(n, 1);
    for (int s = 0; s < n; s++) {
        if (seen[s] || s == skip_vertex) continue;
        c++;
        int top = 0; st[top++] = s; seen[s] = 1;
        while (top) {
            int u = st[--top];
            for (int e = g->head[u]; e != -1; e = g->next[e]) {
                int v = g->to[e];
                if (e / 2 == skip_edge || v == skip_vertex || seen[v]) continue;
                seen[v] = 1; st[top++] = v;
            }
        }
    }
    free(st); free(seen);
    return c;
}

int main(void)
{
    for (int it = 0; it < 500; it++) {
        int n = rnd(1, 25), m = rnd(0, 35);
        Graph g;
        g_random(&g, n, m, 0, 0, 1, 1);
        is_bridge = calloc(g.m / 2 + 1, 1); is_art = calloc(n, 1);
        find_cut(&g);
        int base = components(&g, -1, -1);
        for (int k = 0; k < g.m / 2; k++) assert(is_bridge[k] == (components(&g, k, -1) > base));
        for (int v = 0; v < n; v++) {
            int c = components(&g, -1, v);
            int isolated = 1;                          /* removing an isolated vertex removes a whole component */
            for (int e = g.head[v]; e != -1; e = g.next[e]) if (g.to[e] != v) isolated = 0;
            int want = c > base - isolated;
            assert(is_art[v] == want);
        }
        free(is_bridge); free(is_art); g_free(&g);
    }
    printf("bridges and articulation points OK\n");
    return 0;
}
