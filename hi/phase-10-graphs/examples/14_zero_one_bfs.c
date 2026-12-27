/* उदाहरण 14: 0-1 BFS - जब हर edge का weight 0 या 1 हो तब shortest paths, O(V + E) में
 *             (heap की ज़रूरत नहीं)।
 * DEQUE इस्तेमाल करें: 0-edge पर relax करते समय vertex FRONT पर push करें (समान
 * distance level); 1-edge पर, BACK पर push। Deque हमेशा अधिकतम
 * दो distance मान (d और d+1) क्रम में रखता है - ठीक वही जो Dijkstra का heap
 * देता, पर हर ऑपरेशन O(1) में।
 * असल ज़िंदगी: maze जहाँ सड़क पर चलना free है पर दीवार तोड़ने की
 * लागत 1 है - "कम से कम दीवारें तोड़नी"; metro line बदलने की लागत 1, सफ़र free।
 * Dijkstra से जाँचा गया।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/graph.h"
#include "../solutions/heap.h"

void zero_one_bfs(const Graph *g, int s, long long *dist)
{
    int cap = 2 * (g->m + g->n) + 2, *dq = malloc(cap * sizeof(int));
    int head = cap / 2, tail = cap / 2;                /* बीच में शुरू: दोनों ओर जगह */
    for (int i = 0; i < g->n; i++) dist[i] = INF;
    dist[s] = 0;
    dq[tail++] = s;
    while (head < tail) {
        int u = dq[head++];
        for (int e = g->head[u]; e != -1; e = g->next[e]) {
            int v = g->to[e];
            if (dist[u] + g->w[e] < dist[v]) {
                dist[v] = dist[u] + g->w[e];
                if (g->w[e] == 0) dq[--head] = v;      /* समान level: front */
                else dq[tail++] = v;                   /* अगला level: back */
            }
        }
    }
    free(dq);
}

static void dijkstra(const Graph *g, int s, long long *dist)
{
    Heap h = {0};
    for (int i = 0; i < g->n; i++) dist[i] = INF;
    dist[s] = 0; heap_push(&h, s);
    while (h.n) {
        long long k = heap_pop(&h), d = k >> 20; int u = (int)(k & 0xFFFFF);
        if (d > dist[u]) continue;
        for (int e = g->head[u]; e != -1; e = g->next[e]) if (dist[u] + g->w[e] < dist[g->to[e]]) { dist[g->to[e]] = dist[u] + g->w[e]; heap_push(&h, (dist[g->to[e]] << 20) | g->to[e]); }
    }
    heap_free(&h);
}

int main(void)
{
    for (int it = 0; it < 300; it++) {
        int n = rnd(1, 200), m = rnd(0, 800);
        Graph g;
        g_random(&g, n, m, rnd(0, 1), 0, 0, 1);
        long long *a = malloc(n * sizeof(long long)), *b = malloc(n * sizeof(long long));
        int s = rnd(0, n - 1);
        zero_one_bfs(&g, s, a);
        dijkstra(&g, s, b);
        for (int i = 0; i < n; i++) assert(a[i] == b[i]);
        free(a); free(b); g_free(&g);
    }
    printf("0-1 BFS OK\n");
    return 0;
}
