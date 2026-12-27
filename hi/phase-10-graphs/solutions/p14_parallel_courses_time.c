/* प्रश्न 14: Parallel courses III: course i time[i] महीने लेता है; prerequisites
 *             DAG बनाते हैं; कितने भी courses एक साथ चल सकते हैं।
 *             सब ख़त्म करने के न्यूनतम महीने = सबसे लंबा (भारी) path,
 *             जहाँ path weight = उस पर के course times का योग।
 *   finish[v] = time[v] + max(prerequisites u पर finish[u])
 * topological order (Kahn) में निकाला गया। यह CRITICAL PATH METHOD है।
 * यह भी बताता है कितने courses CRITICAL हैं (कोई भी देरी सब कुछ late करती है):
 * course critical है अगर वह किसी longest path पर हो - वही मान
 * उल्टा निकालें ("latest finish") और compare करें।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "graph.h"

long long min_months(int n, const int *time, int (*pre)[2], int m, int *critical)
{
    Graph g, r; g_init(&g, n, m); g_init(&r, n, m);
    int *indeg = calloc(n, sizeof(int)), *order = malloc(n * sizeof(int)), h = 0, t = 0;
    long long *ef = calloc(n, sizeof(long long)), *lf = malloc(n * sizeof(long long)), total = 0;
    for (int i = 0; i < m; i++) { g_add(&g, pre[i][0], pre[i][1], 1); g_add(&r, pre[i][1], pre[i][0], 1); indeg[pre[i][1]]++; }
    for (int u = 0; u < n; u++) if (!indeg[u]) order[t++] = u;
    while (h < t) { int u = order[h++]; for (int e = g.head[u]; e != -1; e = g.next[e]) if (--indeg[g.to[e]] == 0) order[t++] = g.to[e]; }
    for (int i = 0; i < n; i++) {                      /* सबसे जल्दी finish */
        int v = order[i];
        long long start = 0;
        for (int e = r.head[v]; e != -1; e = r.next[e]) if (ef[r.to[e]] > start) start = ef[r.to[e]];
        ef[v] = start + time[v];
        if (ef[v] > total) total = ef[v];
    }
    for (int i = n - 1; i >= 0; i--) {                 /* project late किए बिना सबसे देर वाला finish */
        int u = order[i];
        lf[u] = total;
        for (int e = g.head[u]; e != -1; e = g.next[e]) { int v = g.to[e]; if (lf[v] - time[v] < lf[u]) lf[u] = lf[v] - time[v]; }
    }
    *critical = 0;
    for (int u = 0; u < n; u++) *critical += ef[u] == lf[u];   /* कोई slack नहीं */
    free(indeg); free(order); free(ef); free(lf); g_free(&g); g_free(&r);
    return total;
}

static long long best_from(int u, int n, const int *time, int (*pre)[2], int m)   /* brute force: u से शुरू होने वाला longest path */
{
    long long b = 0;
    for (int i = 0; i < m; i++) if (pre[i][0] == u) { long long x = best_from(pre[i][1], n, time, pre, m); if (x > b) b = x; }
    return time[u] + b;
}

int main(void)
{
    int time[] = {1, 2, 3, 4, 5}, pre[][2] = {{0, 4}, {1, 4}, {2, 4}, {3, 4}}, crit;
    assert(min_months(5, time, pre, 4, &crit) == 9 && crit == 2);   /* course 3 (4) फिर course 4 (5) */
    int t[12], p[30][2];
    for (int it = 0; it < 2000; it++) {
        int n = rnd(1, 12), m = 0;
        for (int i = 0; i < n; i++) t[i] = rnd(1, 9);
        for (int k = rnd(0, 25); k > 0; k--) { int a = rnd(0, n - 1), b = rnd(0, n - 1); if (a < b) { p[m][0] = a; p[m][1] = b; m++; } }
        long long want = 0;
        for (int u = 0; u < n; u++) { long long x = best_from(u, n, t, p, m); if (x > want) want = x; }
        assert(min_months(n, t, p, m, &crit) == want && crit >= 1);
    }
    printf("p14 OK\n");
    return 0;
}
