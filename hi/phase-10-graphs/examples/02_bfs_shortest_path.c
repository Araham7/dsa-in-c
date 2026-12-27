/* उदाहरण 02: BFS - UNWEIGHTED graph में shortest paths (सबसे कम edges)।
 *
 * s से शुरू करें, सभी पड़ोसियों पर जाएँ (दूरी 1), फिर उनके नए पड़ोसी
 * (दूरी 2), ... एक queue क्रम रखती है। किसी vertex तक पहली बार पहुँचना
 * shortest path से होता है, इसलिए हम dist[] और parent[] वहीं दर्ज करते हैं।
 * Target से parent[] को वापस follow करके path दोबारा बनाएँ।
 * असल ज़िंदगी: social network पर "degrees of separation"; दो stations के बीच सबसे कम
 * metro stops।
 * O(V + E)। सभी weights = 1 वाले Bellman-Ford से जाँचा गया।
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
            if (dist[v] != -1) continue;               /* पहले से खोजा गया */
            dist[v] = dist[u] + 1;                     /* ENQUEUE करते समय mark करें, pop करते समय नहीं */
            parent[v] = u;
            q[tail++] = v;
        }
    }
    free(q);
}

int path_to(const int *parent, int t, int *out)        /* out[] को s से t तक भरता है, उसकी लंबाई लौटाता है */
{
    int k = 0;
    for (int v = t; v != -1; v = parent[v]) out[k++] = v;
    for (int i = 0; i < k / 2; i++) { int x = out[i]; out[i] = out[k - 1 - i]; out[k - 1 - i] = x; }
    return k;
}

int main(void)
{
    /* metro line demo: 0-1-2-3-4 और एक shortcut 1-4 */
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
        for (int round = 0; round < n; round++)        /* हर edge n बार relax करें */
            for (int u = 0; u < n; u++) if (bf[u] >= 0)
                for (int e = g.head[u]; e != -1; e = g.next[e]) { int v = g.to[e]; if (bf[v] < 0 || bf[u] + 1 < bf[v]) bf[v] = bf[u] + 1; }
        for (int i = 0; i < n; i++) {
            assert(d[i] == bf[i]);
            if (d[i] > 0) assert(d[p[i]] == d[i] - 1);  /* parent एक कदम पास है */
        }
        free(d); free(p); free(bf); g_free(&g);
    }
    printf("BFS OK\n");
    return 0;
}
