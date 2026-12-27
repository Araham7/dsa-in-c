/* Problem 09: Kya tum saare n courses khatam kar sakte ho? prereq (a, b) matlab "a se pehle b lo".
 *             Sambhav  <=>  directed graph b -> a mein KOI cycle nahi.
 * Do jawab: Kahn (gino kitne courses nikalte hain) aur 3-colour DFS.
 * Iske khilaaf jaancha: koi course khud tak pahunch sakta hai (transitive closure).
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "graph.h"

int can_finish_kahn(int n, int (*pre)[2], int m)
{
    Graph g; g_init(&g, n, m);
    int *indeg = calloc(n, sizeof(int)), *q = malloc(n * sizeof(int)), h = 0, t = 0;
    for (int i = 0; i < m; i++) { g_add(&g, pre[i][1], pre[i][0], 1); indeg[pre[i][0]]++; }
    for (int u = 0; u < n; u++) if (!indeg[u]) q[t++] = u;
    while (h < t) { int u = q[h++]; for (int e = g.head[u]; e != -1; e = g.next[e]) if (--indeg[g.to[e]] == 0) q[t++] = g.to[e]; }
    free(indeg); free(q); g_free(&g);
    return t == n;
}

static int dfs(const Graph *g, int u, char *col)
{
    col[u] = 1;                                        /* gray */
    for (int e = g->head[u]; e != -1; e = g->next[e]) {
        if (col[g->to[e]] == 1) return 0;              /* back edge = cycle */
        if (col[g->to[e]] == 0 && !dfs(g, g->to[e], col)) return 0;
    }
    col[u] = 2;                                        /* black */
    return 1;
}
int can_finish_dfs(int n, int (*pre)[2], int m)
{
    Graph g; g_init(&g, n, m);
    for (int i = 0; i < m; i++) g_add(&g, pre[i][1], pre[i][0], 1);
    char *col = calloc(n, 1);
    int ok = 1;
    for (int u = 0; u < n && ok; u++) if (!col[u]) ok = dfs(&g, u, col);
    free(col); g_free(&g);
    return ok;
}

int main(void)
{
    int a[][2] = {{1, 0}}, b[][2] = {{1, 0}, {0, 1}};
    assert(can_finish_kahn(2, a, 1) && !can_finish_kahn(2, b, 2) && can_finish_dfs(2, a, 1) && !can_finish_dfs(2, b, 2));
    int p[40][2];
    static char r[20][20];
    for (int it = 0; it < 3000; it++) {
        int n = rnd(1, 20), m = rnd(0, 30);
        for (int i = 0; i < m; i++) { p[i][0] = rnd(0, n - 1); p[i][1] = rnd(0, n - 1); }
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) r[i][j] = 0;
        for (int i = 0; i < m; i++) r[p[i][1]][p[i][0]] = 1;
        for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) if (r[i][k]) for (int j = 0; j < n; j++) if (r[k][j]) r[i][j] = 1;
        int want = 1;
        for (int i = 0; i < n; i++) if (r[i][i]) want = 0;
        assert(can_finish_kahn(n, p, m) == want && can_finish_dfs(n, p, m) == want);
    }
    printf("p09 OK\n");
    return 0;
}
