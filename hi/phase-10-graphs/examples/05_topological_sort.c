/* उदाहरण 05: DAG (directed acyclic graph) का TOPOLOGICAL SORT: ऐसा क्रम जिसमें
 *             हर edge u -> v में u, v से पहले हो।
 * असल ज़िंदगी: कपड़े पहनना (मोज़े जूते से पहले), course prerequisites, build
 * systems (make!), task scheduling, spreadsheet recalculation।
 *
 * (a) KAHN (BFS): बार-बार in-degree 0 वाला vertex output करें और उसकी
 *     edges हटाएँ। अगर V से कम vertices निकले, तो cycle है।
 * (b) DFS: vertices को finishing time के उल्टे क्रम में output करें।
 * Kahn में queue की जगह MIN-heap इस्तेमाल करने से lexicographically सबसे छोटा
 * क्रम मिलता है।  हर परिणाम जाँचा जाता है: हर edge आगे जानी चाहिए।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/graph.h"
#include "../solutions/heap.h"

int kahn(const Graph *g, int *order, int smallest_first)   /* output count लौटाता है (= n अगर और सिर्फ़ अगर DAG) */
{
    int *indeg = calloc(g->n, sizeof(int)), k = 0;
    for (int u = 0; u < g->n; u++) for (int e = g->head[u]; e != -1; e = g->next[e]) indeg[g->to[e]]++;
    Heap h = {0};
    int *q = malloc(g->n * sizeof(int)), head = 0, tail = 0;
    for (int u = 0; u < g->n; u++) if (!indeg[u]) { if (smallest_first) heap_push(&h, u); else q[tail++] = u; }
    while (smallest_first ? h.n > 0 : head < tail) {
        int u = smallest_first ? (int)heap_pop(&h) : q[head++];
        order[k++] = u;
        for (int e = g->head[u]; e != -1; e = g->next[e])
            if (--indeg[g->to[e]] == 0) { if (smallest_first) heap_push(&h, g->to[e]); else q[tail++] = g->to[e]; }
    }
    free(indeg); free(q); heap_free(&h);
    return k;
}

static void dfs(const Graph *g, int u, char *seen, int *order, int *k)
{
    seen[u] = 1;
    for (int e = g->head[u]; e != -1; e = g->next[e]) if (!seen[g->to[e]]) dfs(g, g->to[e], seen, order, k);
    order[(*k)++] = u;                                 /* post-order */
}
void topo_dfs(const Graph *g, int *order)              /* DAG मानता है */
{
    char *seen = calloc(g->n, 1);
    int k = 0;
    for (int u = 0; u < g->n; u++) if (!seen[u]) dfs(g, u, seen, order, &k);
    for (int i = 0; i < k / 2; i++) { int t = order[i]; order[i] = order[k - 1 - i]; order[k - 1 - i] = t; }   /* उलटा */
    free(seen);
}

static int valid(const Graph *g, const int *order)
{
    int *pos = malloc(g->n * sizeof(int)), ok = 1;
    for (int i = 0; i < g->n; i++) pos[order[i]] = i;
    for (int u = 0; u < g->n; u++) for (int e = g->head[u]; e != -1; e = g->next[e]) if (pos[u] >= pos[g->to[e]]) ok = 0;
    free(pos);
    return ok;
}

int main(void)
{
    /* कपड़े पहनना: 0 underwear 1 trousers 2 belt 3 shirt 4 tie 5 jacket 6 socks 7 shoes */
    const char *name[] = {"underwear", "trousers", "belt", "shirt", "tie", "jacket", "socks", "shoes"};
    int ed[][2] = {{0, 1}, {0, 7}, {1, 2}, {1, 7}, {3, 2}, {3, 4}, {4, 5}, {2, 5}, {6, 7}};
    Graph g;
    g_init(&g, 8, 9);
    for (int i = 0; i < 9; i++) g_add(&g, ed[i][0], ed[i][1], 1);
    int order[8];
    assert(kahn(&g, order, 1) == 8 && valid(&g, order));
    printf("dress in this order:");
    for (int i = 0; i < 8; i++) printf(" %s", name[order[i]]);
    printf("\n");
    g_free(&g);

    for (int it = 0; it < 500; it++) {
        int n = rnd(1, 60), m = rnd(0, 150);
        g_init(&g, n, m);
        int *perm = malloc(n * sizeof(int));           /* random DAG: edges एक छिपे random क्रम का पालन करती हैं */
        for (int i = 0; i < n; i++) perm[i] = i;
        for (int i = n - 1; i > 0; i--) { int j = rnd(0, i), t = perm[i]; perm[i] = perm[j]; perm[j] = t; }
        for (int k = 0; k < m; k++) { int a = rnd(0, n - 1), b = rnd(0, n - 1); if (a < b) g_add(&g, perm[a], perm[b], 1); }
        int *o = malloc(n * sizeof(int));
        assert(kahn(&g, o, 0) == n && valid(&g, o));
        topo_dfs(&g, o); assert(valid(&g, o));
        if (n >= 2 && rnd(0, 1)) {                     /* एक back edge जोड़ें -> cycle (अगर यह path बंद करे) */
            g_add(&g, perm[n - 1], perm[0], 1);
            g_add(&g, perm[0], perm[n - 1], 1);         /* पक्का करें: 2-cycle */
            assert(kahn(&g, o, 0) < n);
        }
        free(perm); free(o); g_free(&g);
    }
    printf("topological sort OK\n");
    return 0;
}
