/* उदाहरण 09: BELLMAN-FORD - जब edges ऋणात्मक हो सकती हैं तब shortest paths,
 *             और ऋणात्मक CYCLES का पता लगाना।
 *
 * Shortest path अधिकतम V-1 edges इस्तेमाल करता है, इसलिए हर edge को V-1 बार relax करना
 * पर्याप्त है। अगर V-वाँ round अब भी कुछ बेहतर करे, तो ऋणात्मक cycle तक
 * पहुँचा जा सकता है (आप उसके चक्कर हमेशा लगा सकते हैं, हर बार सस्ता होते हुए)।
 * O(V * E)। जब round कुछ न बदले तो जल्दी निकल जाएँ।
 * असल ज़िंदगी: currency ARBITRAGE - weights -log(rate) के साथ, ऋणात्मक cycle
 * exchanges का loop है जो पैसा बनाता है। Distance-vector routing (RIP) भी।
 * यह भी दिखाता है ऋणात्मक edge के साथ Dijkstra क्यों fail होता है।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/graph.h"

/* अगर s से ऋणात्मक cycle तक पहुँचा जा सके तो 1 लौटाता है; वरना dist[] valid */
int bellman_ford(const Graph *g, int s, long long *dist)
{
    for (int i = 0; i < g->n; i++) dist[i] = INF;
    dist[s] = 0;
    for (int round = 0; round < g->n; round++) {
        int changed = 0;
        for (int u = 0; u < g->n; u++) {
            if (dist[u] == INF) continue;              /* "पहुँच से बाहर" से कभी relax न करें */
            for (int e = g->head[u]; e != -1; e = g->next[e])
                if (dist[u] + g->w[e] < dist[g->to[e]]) { dist[g->to[e]] = dist[u] + g->w[e]; changed = 1; }
        }
        if (!changed) return 0;                        /* जल्दी तय हो गया */
        if (round == g->n - 1) return 1;               /* round V में अब भी बदल रहा: ऋणात्मक cycle */
    }
    return 0;
}

int main(void)
{
    /* Dijkstra जाल:  0 -> 1 (2), 0 -> 2 (5), 2 -> 1 (-4)   असली dist[1] = 1, पर Dijkstra 1 को पहले दूरी 2 पर pop और FINAL कर देता है */
    Graph g;
    g_init(&g, 3, 3);
    g_add(&g, 0, 1, 2); g_add(&g, 0, 2, 5); g_add(&g, 2, 1, -4);
    long long d[3];
    assert(!bellman_ford(&g, 0, d) && d[1] == 1);
    printf("with a negative edge: dist[1] = %lld (Dijkstra, which finalises each vertex once, would say 2)\n", d[1]);
    g_add(&g, 1, 2, 1);                                /* 2 -> 1 -> 2 की लागत -3: ऋणात्मक cycle */
    assert(bellman_ford(&g, 0, d));
    printf("negative cycle detected\n");
    g_free(&g);

    for (int it = 0; it < 500; it++) {                 /* "Floyd-Warshall कहता है कोई पहुँचने लायक i का d[i][i] < 0 है" से तुलना करें */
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
