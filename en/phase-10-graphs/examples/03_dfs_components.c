/* Example 03: DFS - go as DEEP as possible, then back up.
 *
 * Recursive DFS + discovery/finish times, iterative DFS with an explicit stack,
 * and the most common use: CONNECTED COMPONENTS (run DFS from every unvisited
 * vertex; each run labels one component).
 * Real life: exploring a maze by always taking an unexplored corridor and
 * walking back when you hit a dead end (keep one hand on the wall).
 * O(V + E). Both versions must find the same components; checked against a
 * union-find.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/graph.h"

static int timer;
void dfs_rec(const Graph *g, int u, int *comp, int c, int *tin, int *tout)
{
    comp[u] = c;
    tin[u] = timer++;                                  /* discovered */
    for (int e = g->head[u]; e != -1; e = g->next[e])
        if (comp[g->to[e]] == -1) dfs_rec(g, g->to[e], comp, c, tin, tout);
    tout[u] = timer++;                                 /* finished: all descendants done */
}

int components_iter(const Graph *g, int *comp)
{
    int *st = malloc((g->m + g->n + 1) * sizeof(int)), c = 0;
    for (int i = 0; i < g->n; i++) comp[i] = -1;
    for (int s = 0; s < g->n; s++) {
        if (comp[s] != -1) continue;
        int top = 0;
        st[top++] = s;
        while (top) {
            int u = st[--top];
            if (comp[u] != -1) continue;               /* may have been pushed twice */
            comp[u] = c;
            for (int e = g->head[u]; e != -1; e = g->next[e]) if (comp[g->to[e]] == -1) st[top++] = g->to[e];
        }
        c++;
    }
    free(st);
    return c;
}

static int find(int *p, int x) { while (p[x] != x) x = p[x] = p[p[x]]; return x; }

int main(void)
{
    for (int it = 0; it < 300; it++) {
        int n = rnd(1, 80), m = rnd(0, 100);
        Graph g;
        g_random(&g, n, m, 0, 0, 1, 1);
        int *c1 = malloc(n * sizeof(int)), *c2 = malloc(n * sizeof(int)), *tin = malloc(n * sizeof(int)), *tout = malloc(n * sizeof(int)), *p = malloc(n * sizeof(int));
        int k1 = 0;
        for (int i = 0; i < n; i++) c1[i] = -1;
        timer = 0;
        for (int s = 0; s < n; s++) if (c1[s] == -1) dfs_rec(&g, s, c1, k1++, tin, tout);
        int k2 = components_iter(&g, c2);
        for (int i = 0; i < n; i++) p[i] = i;
        int k3 = n;
        for (int u = 0; u < n; u++) for (int e = g.head[u]; e != -1; e = g.next[e]) { int a = find(p, u), b = find(p, g.to[e]); if (a != b) { p[a] = b; k3--; } }
        assert(k1 == k2 && k2 == k3);
        for (int u = 0; u < n; u++) for (int v = 0; v < n; v++) {
            int same = find(p, u) == find(p, v);
            assert((c1[u] == c1[v]) == same && (c2[u] == c2[v]) == same);
        }
        for (int i = 0; i < n; i++) assert(tin[i] < tout[i]);   /* the "parenthesis" property */
        free(c1); free(c2); free(tin); free(tout); free(p); g_free(&g);
    }
    printf("DFS and connected components OK\n");
    return 0;
}
