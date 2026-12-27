/* Example 06: Kya graph BIPARTITE (2-colourable) hai? Start ko 0 rang do, uske
 *             padosiyon ko 1, unke padosiyon ko 0, ... (BFS). Takraav (same rang ke
 *             do vertices ke beech edge) matlab bipartite NAHI.
 * Theorem: bipartite  <=>  ODD lambai ki koi cycle nahi.
 * Asli zindagi: class ko do teams mein aise baantna ki koi do rivals ek
 * team mein na hon; job <-> worker assignment graphs; "two-shift" schedule check karna.
 * Saari 2^n colourings par brute force se jaancha gaya (chhota n).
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
    for (int s = 0; s < g->n && ok; s++) {             /* har component */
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
