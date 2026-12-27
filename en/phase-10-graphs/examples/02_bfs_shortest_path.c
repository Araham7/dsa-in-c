/* Example 02: BFS - shortest paths in an UNWEIGHTED graph (fewest edges).
 *
 * Start at s, visit all neighbours (distance 1), then THEIR new neighbours
 * (distance 2), ... A queue keeps the order. The first time a vertex is reached
 * is along a shortest path, so we record dist[] and parent[] right then.
 * Reconstruct the path by following parent[] back from the target.
 * Real life: "degrees of separation" on a social network; the fewest number of
 * metro stops between two stations.
 * O(V + E). Checked against Bellman-Ford with all weights = 1.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/graph.h"

void bfs(const Graph *g, int s, int *dist, int *parent)
{
    int *q = malloc(g->n * sizeof(int)), head = 0, tail = 0;
    for (int i = 0; i < g->n; i++) { dist[i] = -1; parent[i] = -1; }
    dist[s] = 0;
    q[tail++] = s;
    while (head < tail) {
        int u = q[head++];
        for (int e = g->head[u]; e != -1; e = g->next[e]) {
            int v = g->to[e];
            if (dist[v] != -1) continue;               /* already discovered */
            dist[v] = dist[u] + 1;                     /* mark WHEN ENQUEUING, not when popping */
            parent[v] = u;
            q[tail++] = v;
        }
    }
    free(q);
}

int path_to(const int *parent, int t, int *out)        /* fills out[] from s to t, returns its length */
{
    int k = 0;
    for (int v = t; v != -1; v = parent[v]) out[k++] = v;
    for (int i = 0; i < k / 2; i++) { int x = out[i]; out[i] = out[k - 1 - i]; out[k - 1 - i] = x; }
    return k;
}

int main(void)
{
    /* metro line demo: 0-1-2-3-4 and a shortcut 1-4 */
    Graph g;
    g_init(&g, 6, 16);
    g_add2(&g, 0, 1, 1); g_add2(&g, 1, 2, 1); g_add2(&g, 2, 3, 1); g_add2(&g, 3, 4, 1); g_add2(&g, 1, 4, 1);
    int dist[6], parent[6], path[6];
    bfs(&g, 0, dist, parent);
    int k = path_to(parent, 4, path);
    printf("0 -> 4 in %d stops:", dist[4]);
    for (int i = 0; i < k; i++) printf(" %d", path[i]);
    printf("   (vertex 5 unreachable: dist %d)\n", dist[5]);
    assert(dist[4] == 2 && k == 3 && dist[5] == -1);
    g_free(&g);

    for (int it = 0; it < 200; it++) {
        int n = rnd(1, 60), m = rnd(0, 150);
        g_random(&g, n, m, rnd(0, 1), 0, 1, 1);
        int *d = malloc(n * sizeof(int)), *p = malloc(n * sizeof(int)), *bf = malloc(n * sizeof(int));
        int s = rnd(0, n - 1);
        bfs(&g, s, d, p);
        for (int i = 0; i < n; i++) bf[i] = -1;
        bf[s] = 0;
        for (int round = 0; round < n; round++)        /* relax every edge n times */
            for (int u = 0; u < n; u++) if (bf[u] >= 0)
                for (int e = g.head[u]; e != -1; e = g.next[e]) { int v = g.to[e]; if (bf[v] < 0 || bf[u] + 1 < bf[v]) bf[v] = bf[u] + 1; }
        for (int i = 0; i < n; i++) {
            assert(d[i] == bf[i]);
            if (d[i] > 0) assert(d[p[i]] == d[i] - 1);  /* parent is one step closer */
        }
        free(d); free(p); free(bf); g_free(&g);
    }
    printf("BFS OK\n");
    return 0;
}
