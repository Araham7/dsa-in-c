/* উদাহরণ 10: FLOYD-WARSHALL - সব জোড়ার মধ্যে shortest path, O(V^3)।
 *
 *   d[i][j] = সরাসরি edge-এর weight (বা INF), d[i][i] = 0
 *   for k: for i: for j:  d[i][j] = min(d[i][j], d[i][k] + d[k][j])
 * k-loop-এর ধাপ k শেষ হলে d[i][j] হলো সেই best path যার মাঝের
 * সব vertex 0..k-এর মধ্যে (এটাই DP ভাবনা - Phase 12-এর ঝলক)।
 * k অবশ্যই সবচেয়ে বাইরের loop।  ঋণাত্মক edge-এ চলে; d[i][i] < 0 মানে
 * i ঋণাত্মক cycle-এ।  nxt[i][j] আসল path আবার বানায়।
 * বাস্তব জীবন: road atlas-এ ছাপা দূরত্ব-তালিকা; ছোট dense graph (V <= ~400)।
 * প্রতিটি source থেকে চালানো Dijkstra দিয়ে যাচাই।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/graph.h"

#define MAXV 60
static long long d[MAXV][MAXV];
static int nxt[MAXV][MAXV];

void floyd(const Graph *g)
{
    int n = g->n;
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) { d[i][j] = i == j ? 0 : INF; nxt[i][j] = -1; }
    for (int i = 0; i < n; i++) nxt[i][i] = i;
    for (int u = 0; u < n; u++) for (int e = g->head[u]; e != -1; e = g->next[e])
        if (g->w[e] < d[u][g->to[e]]) { d[u][g->to[e]] = g->w[e]; nxt[u][g->to[e]] = g->to[e]; }
    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++) {
            if (d[i][k] == INF) continue;
            for (int j = 0; j < n; j++)
                if (d[k][j] < INF && d[i][k] + d[k][j] < d[i][j]) { d[i][j] = d[i][k] + d[k][j]; nxt[i][j] = nxt[i][k]; }
        }
}

int path(int i, int j, int *out)                       /* অপৌঁছনীয় হলে 0 */
{
    if (nxt[i][j] == -1) return 0;
    int k = 0;
    out[k++] = i;
    while (i != j) { i = nxt[i][j]; out[k++] = i; }
    return k;
}

static void dijkstra_ref(const Graph *g, int s, long long *dist)   /* O(V^2) */
{
    char done[MAXV] = {0};
    for (int i = 0; i < g->n; i++) dist[i] = INF;
    dist[s] = 0;
    for (int it = 0; it < g->n; it++) {
        int u = -1;
        for (int i = 0; i < g->n; i++) if (!done[i] && (u < 0 || dist[i] < dist[u])) u = i;
        if (dist[u] == INF) break;
        done[u] = 1;
        for (int e = g->head[u]; e != -1; e = g->next[e]) if (dist[u] + g->w[e] < dist[g->to[e]]) dist[g->to[e]] = dist[u] + g->w[e];
    }
}

int main(void)
{
    long long ref[MAXV];
    int p[MAXV + 1];
    for (int it = 0; it < 200; it++) {
        int n = rnd(1, MAXV), m = rnd(0, 300);
        Graph g;
        g_random(&g, n, m, 1, 0, 0, 50);
        floyd(&g);
        for (int s = 0; s < n; s++) {
            dijkstra_ref(&g, s, ref);
            for (int t = 0; t < n; t++) {
                assert(d[s][t] == ref[t]);
                int k = path(s, t, p);
                if (ref[t] == INF) { assert(k == 0); continue; }
                long long sum = 0;                     /* path ধরে চলো, প্রতিবেশীদের মধ্যে সবচেয়ে সস্তা edge যোগ করো */
                for (int i = 0; i + 1 < k; i++) {
                    long long best = INF;
                    for (int e = g.head[p[i]]; e != -1; e = g.next[e]) if (g.to[e] == p[i + 1] && g.w[e] < best) best = g.w[e];
                    assert(best < INF);
                    sum += best;
                }
                assert(sum == ref[t]);
            }
        }
        g_free(&g);
    }
    printf("Floyd-Warshall OK (distances and paths)\n");
    return 0;
}
