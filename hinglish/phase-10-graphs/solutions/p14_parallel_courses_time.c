/* Problem 14: Parallel courses III: course i time[i] mahine leta hai; prerequisites
 *             DAG banate hain; kitne bhi courses ek saath chal sakte hain.
 *             Sab khatam karne ke minimum mahine = SABSE LAMBA (bhaari) path,
 *             jahan path weight = us par ke course times ka jod.
 *   finish[v] = time[v] + max(prerequisites u par finish[u])
 * topological order (Kahn) mein nikala gaya. Yeh CRITICAL PATH METHOD hai.
 * Yeh bhi batata hai kitne courses CRITICAL hain (koi bhi deri sab kuch late karti hai):
 * course critical hai agar woh kisi longest path par ho - wahi values
 * ULTA nikaalo ("latest finish") aur compare karo.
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
    for (int i = 0; i < n; i++) {                      /* sabse jaldi finish */
        int v = order[i];
        long long start = 0;
        for (int e = r.head[v]; e != -1; e = r.next[e]) if (ef[r.to[e]] > start) start = ef[r.to[e]];
        ef[v] = start + time[v];
        if (ef[v] > total) total = ef[v];
    }
    for (int i = n - 1; i >= 0; i--) {                 /* project late kiye bina sabse der wala finish */
        int u = order[i];
        lf[u] = total;
        for (int e = g.head[u]; e != -1; e = g.next[e]) { int v = g.to[e]; if (lf[v] - time[v] < lf[u]) lf[u] = lf[v] - time[v]; }
    }
    *critical = 0;
    for (int u = 0; u < n; u++) *critical += ef[u] == lf[u];   /* koi slack nahi */
    free(indeg); free(order); free(ef); free(lf); g_free(&g); g_free(&r);
    return total;
}

static long long best_from(int u, int n, const int *time, int (*pre)[2], int m)   /* brute force: u se shuru hone wala longest path */
{
    long long b = 0;
    for (int i = 0; i < m; i++) if (pre[i][0] == u) { long long x = best_from(pre[i][1], n, time, pre, m); if (x > b) b = x; }
    return time[u] + b;
}

int main(void)
{
    int time[] = {1, 2, 3, 4, 5}, pre[][2] = {{0, 4}, {1, 4}, {2, 4}, {3, 4}}, crit;
    assert(min_months(5, time, pre, 4, &crit) == 9 && crit == 2);   /* course 3 (4) phir course 4 (5) */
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
