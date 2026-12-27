/* Problem 10: Saare courses lene ka ek KRAM return karo (ya batao ki asambhav hai), aur
 *             SEMESTERS ki minimum sankhya agar har semester mein kitne bhi courses
 *             liye ja sakein (jab unke prerequisites ho jaayein).
 * Kahn ka algorithm LEVEL DAR LEVEL process kiya: level 1 = bina
 * prerequisites wale courses, level 2 = jo level 1 se khule, ... #levels = semesters
 * (= DAG mein sabse lamba path, vertices mein gina).
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "graph.h"

/* #semesters return karta hai (asambhav ho to 0); order[] ko valid kram milta hai */
int schedule(int n, int (*pre)[2], int m, int *order)
{
    Graph g; g_init(&g, n, m);
    int *indeg = calloc(n, sizeof(int)), h = 0, t = 0, levels = 0;
    for (int i = 0; i < m; i++) { g_add(&g, pre[i][1], pre[i][0], 1); indeg[pre[i][0]]++; }
    for (int u = 0; u < n; u++) if (!indeg[u]) order[t++] = u;
    while (h < t) {
        int end = t;                                   /* abhi queue mein sab = yeh semester */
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
        for (int i = 0; i < m; i++) { int a = rnd(0, n - 1), b = rnd(0, n - 1); if (rnd(0, 9) && a < b) { int t = a; a = b; b = t; } p[i][0] = a; p[i][1] = b; }  /* zyadatar acyclic */
        int sem = schedule(n, p, m, o);
        /* reference: "level[a] >= level[b] + 1" ko n+1 baar relax karke sabse lambi chain */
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
        if (sem) {                                     /* kram ko har prerequisite ka paalan karna chahiye */
            int pos[20];
            for (int i = 0; i < n; i++) pos[o[i]] = i;
            for (int i = 0; i < m; i++) assert(pos[p[i][1]] < pos[p[i][0]]);
        }
    }
    printf("p10 OK\n");
    return 0;
}
