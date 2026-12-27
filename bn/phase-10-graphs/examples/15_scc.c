/* উদাহরণ 15: Directed graph-এর STRONGLY CONNECTED COMPONENT (SCC):
 *             maximal group যেখানে প্রতিটি vertex অন্য প্রতিটিতে পৌঁছাতে পারে।
 *
 * (a) KOSARAJU: 1) DFS, vertex finish time অনুযায়ী record করো।
 *               2) সব edge উল্টাও।
 *               3) উল্টো graph-এ অবরোহী finish time-এ DFS;
 *                  প্রতিটি DFS tree একটি SCC।
 * (b) TARJAN (একটি DFS): low[u] = u-এর subtree থেকে পৌঁছনীয় ক্ষুদ্রতম discovery time
 *     যা এখনো stack-এ থাকা vertex-এ সর্বোচ্চ একটি back edge ব্যবহার করে।
 *     low[u] == tin[u] হলে u একটি SCC-র root: stack u পর্যন্ত pop করো।
 * প্রতিটি SCC-কে একটি vertex-এ সংকুচিত করলে DAG পাওয়া যায় ("condensation")।
 * বাস্তব জীবন: web page-এর group যারা সবাই একে অপরকে link করে; software module-এর
 * মধ্যে circular dependency; "one-way road network-এ কোন শহর একে অপরে
 * পৌঁছাতে পারে"।
 * যাচাই: দুটোই "u, v একই SCC-তে <=> reach[u][v] && reach[v][u]"-এর সাথে মেলে।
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
    order[(*k)++] = u;                                 /* শেষ */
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
    for (int u = 0; u < n; u++) for (int e = g->head[u]; e != -1; e = g->next[e]) g_add(&r, g->to[e], u, 1);   /* উল্টো */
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
        else if (on[v] && tin[v] < low[u]) low[u] = tin[v];   /* বর্তমান stack-এ back edge */
    }
    if (low[u] == tin[u]) {                            /* u একটি SCC root */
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
