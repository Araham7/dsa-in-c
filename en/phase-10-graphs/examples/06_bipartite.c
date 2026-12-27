/* Example 06: Is a graph BIPARTITE (2-colourable)? Colour the start 0, its
 *             neighbours 1, their neighbours 0, ... (BFS). A conflict (an edge
 *             between two vertices of the same colour) means NOT bipartite.
 * Theorem: bipartite  <=>  no cycle of ODD length.
 * Real life: splitting a class into two teams so that no two rivals are in the
 * same team; job <-> worker assignment graphs; checking a "two-shift" schedule.
 * Checked against brute force over all 2^n colourings (small n).
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/graph.h"

int bipartite(const Graph *g, int *color)
{
    int *q = malloc(g->n * sizeof(int));
    for (int i = 0; i < g->n; i++) color[i] = -1;
    int ok = 1;
    for (int s = 0; s < g->n && ok; s++) {             /* every component */
        if (color[s] != -1) continue;
        int head = 0, tail = 0;
        color[s] = 0;
        q[tail++] = s;
        while (head < tail && ok) {
            int u = q[head++];
            for (int e = g->head[u]; e != -1; e = g->next[e]) {
                int v = g->to[e];
                if (color[v] == -1) { color[v] = 1 - color[u]; q[tail++] = v; }
                else if (color[v] == color[u]) { ok = 0; break; }   /* odd cycle */
            }
        }
    }
    free(q);
    return ok;
}

int main(void)
{
    for (int it = 0; it < 1000; it++) {
        int n = rnd(1, 12), m = rnd(0, 14);
        Graph g;
        g_random(&g, n, m, 0, 0, 1, 1);
        int col[12], want = 0;
        for (int mask = 0; mask < (1 << n) && !want; mask++) {
            int ok = 1;
            for (int u = 0; u < n && ok; u++) for (int e = g.head[u]; e != -1; e = g.next[e]) if ((mask >> u & 1) == (mask >> g.to[e] & 1)) { ok = 0; break; }
            want = ok;
        }
        int got = bipartite(&g, col);
        assert(got == want);
        if (got) for (int u = 0; u < n; u++) for (int e = g.head[u]; e != -1; e = g.next[e]) assert(col[u] != col[g.to[e]]);
        g_free(&g);
    }
    printf("bipartite check OK\n");
    return 0;
}
