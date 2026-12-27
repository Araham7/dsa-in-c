/* উদাহরণ 09: BELLMAN-FORD - edge ঋণাত্মক হতে পারলে shortest path,
 *             আর ঋণাত্মক CYCLE শনাক্ত করা।
 *
 * Shortest path সর্বোচ্চ V-1টি edge ব্যবহার করে, তাই প্রতিটি edge V-1 বার relax করা
 * যথেষ্ট। V-তম round এখনো কিছু উন্নত করলে ঋণাত্মক cycle-এ
 * পৌঁছানো যায় (তুমি অনন্তকাল ঘুরতে পারো, প্রতিবার সস্তা হয়ে)।
 * O(V * E)। Round কিছু না বদলালে আগেই বেরিয়ে যাও।
 * বাস্তব জীবন: currency ARBITRAGE - weight -log(rate) হলে ঋণাত্মক cycle হলো
 * বিনিময়ের loop যা লাভ দেয়। Distance-vector routing (RIP)-ও।
 * এটি দেখায় ঋণাত্মক edge-এ Dijkstra কেন ব্যর্থ হয়।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/graph.h"

/* s থেকে ঋণাত্মক cycle-এ পৌঁছানো গেলে 1 ফেরত দেয়; নইলে dist[] বৈধ */
int bellman_ford(const Graph *g, int s, long long *dist)
{
    for (int i = 0; i < g->n; i++) dist[i] = INF;
    dist[s] = 0;
    for (int round = 0; round < g->n; round++) {
        int changed = 0;
        for (int u = 0; u < g->n; u++) {
            if (dist[u] == INF) continue;              /* "অপৌঁছনীয়" থেকে কখনো relax কোরো না */
            for (int e = g->head[u]; e != -1; e = g->next[e])
                if (dist[u] + g->w[e] < dist[g->to[e]]) { dist[g->to[e]] = dist[u] + g->w[e]; changed = 1; }
        }
        if (!changed) return 0;                        /* আগেই স্থির */
        if (round == g->n - 1) return 1;               /* round V-এ এখনো বদলাচ্ছে: ঋণাত্মক cycle */
    }
    return 0;
}

int main(void)
{
    /* Dijkstra ফাঁদ:  0 -> 1 (2), 0 -> 2 (5), 2 -> 1 (-4)   আসল dist[1] = 1, কিন্তু Dijkstra 1-কে আগে দূরত্ব 2-এ pop করে চূড়ান্ত করে */
    Graph g;
    g_init(&g, 3, 3);
    g_add(&g, 0, 1, 2); g_add(&g, 0, 2, 5); g_add(&g, 2, 1, -4);
    long long d[3];
    assert(!bellman_ford(&g, 0, d) && d[1] == 1);
    printf("with a negative edge: dist[1] = %lld (Dijkstra, which finalises each vertex once, would say 2)\n", d[1]);
    g_add(&g, 1, 2, 1);                                /* 2 -> 1 -> 2-এর খরচ -3: ঋণাত্মক cycle */
    assert(bellman_ford(&g, 0, d));
    printf("negative cycle detected\n");
    g_free(&g);

    for (int it = 0; it < 500; it++) {                 /* "Floyd-Warshall বলে পৌঁছনীয় কোনো i-এর d[i][i] < 0"-এর সাথে তুলনা করো */
        int n = rnd(1, 15), m = rnd(0, 30);
        g_random(&g, n, m, 1, 0, -3, 10);
        long long fw[15][15];
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) fw[i][j] = i == j ? 0 : INF;
        for (int u = 0; u < n; u++) for (int e = g.head[u]; e != -1; e = g.next[e]) if (g.w[e] < fw[u][g.to[e]]) fw[u][g.to[e]] = g.w[e];
        for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) for (int j = 0; j < n; j++)
            if (fw[i][k] < INF && fw[k][j] < INF && fw[i][k] + fw[k][j] < fw[i][j]) fw[i][j] = fw[i][k] + fw[k][j];
        int s = rnd(0, n - 1), want = 0;
        for (int v = 0; v < n; v++) if (fw[s][v] < INF && fw[v][v] < 0) want = 1;
        long long *dist = malloc(n * sizeof(long long));
        int got = bellman_ford(&g, s, dist);
        assert(got == want);
        if (!got) for (int v = 0; v < n; v++) assert(dist[v] == fw[s][v]);
        free(dist); g_free(&g);
    }
    printf("Bellman-Ford OK\n");
    return 0;
}
