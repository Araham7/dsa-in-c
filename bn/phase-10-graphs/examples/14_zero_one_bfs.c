/* উদাহরণ 14: 0-1 BFS - প্রতিটি edge-এর weight 0 বা 1 হলে shortest path, O(V + E)-এ
 *             (heap লাগে না)।
 * DEQUE ব্যবহার করো: 0-edge-এ relax করলে vertex FRONT-এ push করো (একই
 * দূরত্ব স্তর); 1-edge-এ BACK-এ push। Deque সবসময় সর্বোচ্চ
 * দুটি দূরত্ব মান (d আর d+1) ক্রমে রাখে - ঠিক যা Dijkstra-র heap
 * দিত, কিন্তু প্রতি অপারেশন O(1)-এ।
 * বাস্তব জীবন: maze যেখানে রাস্তায় হাঁটা free কিন্তু দেয়াল ভাঙার
 * খরচ 1 - "ন্যূনতম দেয়াল ভাঙা"; metro line বদলানোর খরচ 1, চড়া free।
 * Dijkstra দিয়ে যাচাই।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/graph.h"
#include "../solutions/heap.h"

void zero_one_bfs(const Graph *g, int s, long long *dist)
{
    int cap = 2 * (g->m + g->n) + 2, *dq = malloc(cap * sizeof(int));
    int head = cap / 2, tail = cap / 2;                /* মাঝে শুরু: দুই দিকে জায়গা */
    for (int i = 0; i < g->n; i++) dist[i] = INF;
    dist[s] = 0;
    dq[tail++] = s;
    while (head < tail) {
        int u = dq[head++];
        for (int e = g->head[u]; e != -1; e = g->next[e]) {
            int v = g->to[e];
            if (dist[u] + g->w[e] < dist[v]) {
                dist[v] = dist[u] + g->w[e];
                if (g->w[e] == 0) dq[--head] = v;      /* একই level: front */
                else dq[tail++] = v;                   /* পরের level: back */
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
