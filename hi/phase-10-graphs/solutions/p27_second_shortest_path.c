/* प्रश्न 27: 0 से n-1 तक SECOND shortest path की लंबाई: सबसे छोटी path
 *             लंबाई जो shortest से STRICTLY बड़ी हो (paths vertices और edges
 *             दोबारा visit कर सकते हैं)। Weighted, directed।
 * Dijkstra जो हर vertex पर दो मान रखता है, d1 <= d2 (best और strictly second best)।
 * हर heap entry (d, v) d1[v] को बेहतर कर सकती है (पुराना d1 d2 में जाता है) या d2[v] को।
 * एक vertex अधिकतम दो बार expand होता है।
 * Walk लंबाइयों पर DP से जाँचा: can[L][v] = "0 से कुल
 * ठीक L लंबाई का कोई walk v पर ख़त्म होता है" (ठीक है क्योंकि weights छोटे धनात्मक integers हैं)।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "graph.h"
#include "heap.h"

long long second_shortest(const Graph *g)
{
    int n = g->n;
    long long *d1 = malloc(n * sizeof(long long)), *d2 = malloc(n * sizeof(long long));
    for (int i = 0; i < n; i++) d1[i] = d2[i] = INF;
    Heap h = {0};
    d1[0] = 0; heap_push(&h, 0);
    while (h.n) {
        long long key = heap_pop(&h), d = key >> 20; int u = (int)(key & 0xFFFFF);
        if (d > d2[u]) continue;                       /* दोनों से बुरा: बेकार */
        for (int e = g->head[u]; e != -1; e = g->next[e]) {
            int v = g->to[e];
            long long nd = d + g->w[e];
            if (nd < d1[v]) { d2[v] = d1[v]; d1[v] = nd; heap_push(&h, (nd << 20) | v); if (d2[v] < INF) heap_push(&h, (d2[v] << 20) | v); }
            else if (nd > d1[v] && nd < d2[v]) { d2[v] = nd; heap_push(&h, (nd << 20) | v); }
        }
    }
    long long r = d2[n - 1];
    heap_free(&h); free(d1); free(d2);
    return r == INF ? -1 : r;
}

/* reference: 0 से कौन-सी walk लंबाइयाँ <= LIMIT n-1 पर ख़त्म हो सकती हैं? */
#define LIMIT 60
static char seen_len[LIMIT + 1];
static void walk_lengths(const Graph *g)
{
    static char can[LIMIT + 1][8];
    for (int L = 0; L <= LIMIT; L++) for (int v = 0; v < g->n; v++) can[L][v] = 0;
    can[0][0] = 1;
    for (int L = 0; L <= LIMIT; L++)
        for (int u = 0; u < g->n; u++) if (can[L][u])
            for (int e = g->head[u]; e != -1; e = g->next[e]) if (L + g->w[e] <= LIMIT) can[L + g->w[e]][g->to[e]] = 1;
    for (int L = 0; L <= LIMIT; L++) seen_len[L] = can[L][g->n - 1];
}

int main(void)
{
    for (int it = 0; it < 1000; it++) {
        int n = rnd(1, 6), m = rnd(0, 9);
        Graph g;
        g_random(&g, n, m, 1, 0, 3, 9);
        walk_lengths(&g);
        int first = -1, second = -1;
        for (int L = 0; L <= LIMIT; L++) if (seen_len[L]) { if (first < 0) first = L; else { second = L; break; } }
        long long got = second_shortest(&g);
        if (second >= 0) assert(got == second);
        else assert(got == -1 || got > LIMIT);         /* brute-force सीमा के अंदर नहीं मिला */
        g_free(&g);
    }
    printf("p27 OK\n");
    return 0;
}
