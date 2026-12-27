/* Example 09: BELLMAN-FORD - jab edges NEGATIVE ho sakti hain tab shortest paths,
 *             aur NEGATIVE CYCLES ka pata lagana.
 *
 * Shortest path zyada se zyada V-1 edges use karta hai, isliye HAR edge ko V-1 baar relax karna
 * kaafi hai. Agar V-th round ab bhi kuch behtar kare, to negative cycle tak
 * pahuncha ja sakta hai (tum uske chakkar hamesha laga sakte ho, har baar sasta hote hue).
 * O(V * E). Jab round kuch na badle to jaldi nikal jao.
 * Asli zindagi: currency ARBITRAGE - weights -log(rate) ke saath, negative cycle
 * exchanges ka loop hai jo paisa banata hai. Distance-vector routing (RIP) bhi.
 * Yeh bhi dikhata hai negative edge ke saath Dijkstra KYUN fail hota hai.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/graph.h"

/* agar s se negative cycle tak pahuncha ja sake to 1 return karta hai; warna dist[] valid */
int bellman_ford(const Graph *g, int s, long long *dist)
{
    for (int i = 0; i < g->n; i++) dist[i] = INF;
    dist[s] = 0;
    for (int round = 0; round < g->n; round++) {
        int changed = 0;
        for (int u = 0; u < g->n; u++) {
            if (dist[u] == INF) continue;              /* "pahunch se bahar" se kabhi relax mat karo */
            for (int e = g->head[u]; e != -1; e = g->next[e])
                if (dist[u] + g->w[e] < dist[g->to[e]]) { dist[g->to[e]] = dist[u] + g->w[e]; changed = 1; }
        }
        if (!changed) return 0;                        /* jaldi tay ho gaya */
        if (round == g->n - 1) return 1;               /* round V mein ab bhi badal raha: negative cycle */
    }
    return 0;
}

int main(void)
{
    /* Dijkstra jaal:  0 -> 1 (2), 0 -> 2 (5), 2 -> 1 (-4)   asli dist[1] = 1, par Dijkstra 1 ko pehle doori 2 par pop aur FINAL kar deta hai */
    Graph g;
    g_init(&g, 3, 3);
    g_add(&g, 0, 1, 2); g_add(&g, 0, 2, 5); g_add(&g, 2, 1, -4);
    long long d[3];
    assert(!bellman_ford(&g, 0, d) && d[1] == 1);
    printf("with a negative edge: dist[1] = %lld (Dijkstra, which finalises each vertex once, would say 2)\n", d[1]);
    g_add(&g, 1, 2, 1);                                /* 2 -> 1 -> 2 ki keemat -3: negative cycle */
    assert(bellman_ford(&g, 0, d));
    printf("negative cycle detected\n");
    g_free(&g);

    for (int it = 0; it < 500; it++) {                 /* "Floyd-Warshall kehta hai koi pahunchne laayak i ka d[i][i] < 0 hai" se tulna karo */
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
