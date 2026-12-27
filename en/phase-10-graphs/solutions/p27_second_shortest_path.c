/* Problem 27: Length of the SECOND shortest path from 0 to n-1: the smallest path
 *             length that is STRICTLY greater than the shortest one (paths may
 *             revisit vertices and edges). Weighted, directed.
 * Dijkstra that keeps TWO values per vertex, d1 <= d2 (best and strictly second best).
 * Each heap entry (d, v) can improve d1[v] (old d1 moves down to d2) or d2[v].
 * A vertex is expanded at most twice.
 * Checked against a DP over walk lengths: can[L][v] = "some walk from 0 of total
 * length exactly L ends at v" (fine because weights are small positive integers).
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
        if (d > d2[u]) continue;                       /* worse than both: useless */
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

/* reference: which walk lengths <= LIMIT from 0 can end at n-1? */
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
        else assert(got == -1 || got > LIMIT);         /* not found within the brute-force limit */
        g_free(&g);
    }
    printf("p27 OK\n");
    return 0;
}
