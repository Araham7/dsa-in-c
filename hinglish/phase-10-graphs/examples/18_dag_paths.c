/* Example 18: DAG mein O(V + E) mein shortest aur LONGEST paths - aur
 *             project ka CRITICAL PATH.
 *
 * DAG mein, vertices ko TOPOLOGICAL order mein process karo aur unki out-edges ek baar relax karo.
 * v ka har predecessor v se pehle khatam hota hai, isliye pahunchne par dist[v] final hai.
 *   - NEGATIVE weights ke saath chalta hai (Dijkstra ki pabandiyan nahi, Bellman-Ford ki keemat nahi)
 *   - LONGEST path: min ki jagah max ke saath wahi loop (sabse lamba path general
 *     graphs mein NP-hard hai, DAGs mein aasaan)
 * Asli zindagi: project planning (CPM / PERT). Tasks ki durations aur
 * prerequisites hain; project ka sabse jaldi finish time LONGEST path hai,
 * aur us par ke tasks "critical" hain: wahan koi bhi deri sab kuch late karti hai.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/graph.h"

static int topo(const Graph *g, int *order)            /* Kahn */
{
    int *indeg = calloc(g->n, sizeof(int)), h = 0, t = 0;
    for (int u = 0; u < g->n; u++) for (int e = g->head[u]; e != -1; e = g->next[e]) indeg[g->to[e]]++;
    for (int u = 0; u < g->n; u++) if (!indeg[u]) order[t++] = u;
    while (h < t) { int u = order[h++]; for (int e = g->head[u]; e != -1; e = g->next[e]) if (--indeg[g->to[e]] == 0) order[t++] = g->to[e]; }
    free(indeg);
    return t;
}

void dag_paths(const Graph *g, int s, long long *shortest, long long *longest)
{
    int *order = malloc(g->n * sizeof(int));
    topo(g, order);
    for (int i = 0; i < g->n; i++) { shortest[i] = INF; longest[i] = -INF; }
    shortest[s] = longest[s] = 0;
    for (int i = 0; i < g->n; i++) {
        int u = order[i];
        for (int e = g->head[u]; e != -1; e = g->next[e]) {
            int v = g->to[e];
            if (shortest[u] < INF && shortest[u] + g->w[e] < shortest[v]) shortest[v] = shortest[u] + g->w[e];
            if (longest[u] > -INF && longest[u] + g->w[e] > longest[v]) longest[v] = longest[u] + g->w[e];
        }
    }
    free(order);
}

/* brute force: DFS se s se har path try karo (chhote DAGs ke liye theek) */
static void all_paths(const Graph *g, int u, long long len, long long *mn, long long *mx)
{
    if (len < mn[u]) mn[u] = len;
    if (len > mx[u]) mx[u] = len;
    for (int e = g->head[u]; e != -1; e = g->next[e]) all_paths(g, g->to[e], len + g->w[e], mn, mx);
}

int main(void)
{
    /* project: 0 start, 1 design(3), 2 parts kharidna(2), 3 build(4), 4 test(2), 5 end
     * edge weight = jis task ko hum chhod rahe hain uski duration */
    Graph g;
    g_init(&g, 6, 8);
    g_add(&g, 0, 1, 0); g_add(&g, 0, 2, 0);
    g_add(&g, 1, 3, 3); g_add(&g, 2, 3, 2);            /* build ko design aur parts chahiye */
    g_add(&g, 1, 4, 3);                                /* test plan ko design chahiye */
    g_add(&g, 3, 4, 4); g_add(&g, 4, 5, 2);
    long long sh[6], lo[6];
    dag_paths(&g, 0, sh, lo);
    printf("earliest project finish = %lld days (critical path: design -> build -> test)\n", lo[5]);
    assert(lo[5] == 9);
    g_free(&g);

    for (int it = 0; it < 500; it++) {
        int n = rnd(1, 12), m = rnd(0, 25);
        g_init(&g, n, m);
        for (int k = 0; k < m; k++) { int a = rnd(0, n - 1), b = rnd(0, n - 1); if (a < b) g_add(&g, a, b, rnd(-10, 10)); }   /* a < b: acyclic */
        long long *s1 = malloc(n * sizeof(long long)), *l1 = malloc(n * sizeof(long long)), *s2 = malloc(n * sizeof(long long)), *l2 = malloc(n * sizeof(long long));
        int src = rnd(0, n - 1);
        dag_paths(&g, src, s1, l1);
        for (int i = 0; i < n; i++) { s2[i] = INF; l2[i] = -INF; }
        all_paths(&g, src, 0, s2, l2);
        for (int i = 0; i < n; i++) assert(s1[i] == s2[i] && l1[i] == l2[i]);
        free(s1); free(l1); free(s2); free(l2); g_free(&g);
    }
    printf("DAG shortest/longest paths OK\n");
    return 0;
}
