/* Problem 10: Return an ORDER to take all courses (or report it's impossible), and
 *             the minimum number of SEMESTERS if any number of courses can be
 *             taken per semester (once their prerequisites are done).
 * Kahn's algorithm processed LEVEL BY LEVEL: level 1 = courses with no
 * prerequisites, level 2 = those unlocked by level 1, ... #levels = semesters
 * (= longest path in the DAG, counted in vertices).
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "graph.h"

/* returns #semesters (0 if impossible); order[] gets a valid order */
int schedule(int n, int (*pre)[2], int m, int *order)
{
    Graph g; g_init(&g, n, m);
    int *indeg = calloc(n, sizeof(int)), h = 0, t = 0, levels = 0;
    for (int i = 0; i < m; i++) { g_add(&g, pre[i][1], pre[i][0], 1); indeg[pre[i][0]]++; }
    for (int u = 0; u < n; u++) if (!indeg[u]) order[t++] = u;
    while (h < t) {
        int end = t;                                   /* everything queued now = this semester */
        levels++;
        for (; h < end; h++) {
            int u = order[h];
            for (int e = g.head[u]; e != -1; e = g.next[e]) if (--indeg[g.to[e]] == 0) order[t++] = g.to[e];
        }
    }
    free(indeg); g_free(&g);
    return t == n ? levels : 0;
}

int main(void)
{
    int pre[][2] = {{1, 0}, {2, 0}, {3, 1}, {3, 2}}, o[40];
    assert(schedule(4, pre, 4, o) == 3);
    int p[40][2];
    for (int it = 0; it < 3000; it++) {
        int n = rnd(1, 20), m = rnd(0, 30);
        for (int i = 0; i < m; i++) { int a = rnd(0, n - 1), b = rnd(0, n - 1); if (rnd(0, 9) && a < b) { int t = a; a = b; b = t; } p[i][0] = a; p[i][1] = b; }  /* mostly acyclic */
        int sem = schedule(n, p, m, o);
        /* reference: longest chain by relaxing "level[a] >= level[b] + 1" n+1 times */
        int lvl[20], cyc = 0;
        for (int i = 0; i < n; i++) lvl[i] = 1;
        for (int round = 0; round <= n; round++) {
            int ch = 0;
            for (int i = 0; i < m; i++) if (lvl[p[i][1]] + 1 > lvl[p[i][0]]) { lvl[p[i][0]] = lvl[p[i][1]] + 1; ch = 1; }
            if (round == n && ch) cyc = 1;
        }
        int want = 0;
        if (!cyc) for (int i = 0; i < n; i++) if (lvl[i] > want) want = lvl[i];
        assert(sem == want);
        if (sem) {                                     /* order must respect every prerequisite */
            int pos[20];
            for (int i = 0; i < n; i++) pos[o[i]] = i;
            for (int i = 0; i < m; i++) assert(pos[p[i][1]] < pos[p[i][0]]);
        }
    }
    printf("p10 OK\n");
    return 0;
}
