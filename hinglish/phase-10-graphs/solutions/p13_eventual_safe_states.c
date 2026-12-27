/* Problem 13: Directed graph mein, node SAFE hai agar usse HAR path ek
 *             terminal node (koi outgoing edges nahi) par khatam ho - yaani woh kabhi cycle mein atak nahi sakta.
 *             Saare safe nodes badhte kram mein return karo.
 * Do tareeke:
 *   (a) 3-colour DFS: node safe hai agar aur sirf agar uska DFS bina gray node se mile khatam ho.
 *   (b) ULTA graph + Kahn: terminal nodes safe hain; node tab safe banta hai jab uski SAARI
 *       out-edges safe nodes tak jaati hon (uski out-degree ulti gino).
 * Iske khilaaf jaancha: kya node cycle tak pahunch sakta hai? (closure: cycle par kisi node tak pahunchta hai)
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "graph.h"

static int safe_dfs(const Graph *g, int u, char *col)  /* 1 gray, 2 safe, 3 unsafe */
{
    if (col[u]) return col[u] == 2;
    col[u] = 1;
    for (int e = g->head[u]; e != -1; e = g->next[e]) if (!safe_dfs(g, g->to[e], col)) { col[u] = 3; return 0; }
    col[u] = 2;
    return 1;
}
int safe_a(const Graph *g, int *out) { char *col = calloc(g->n, 1); int k = 0; for (int u = 0; u < g->n; u++) if (safe_dfs(g, u, col)) out[k++] = u; free(col); return k; }

int safe_b(const Graph *g, int *out)
{
    int n = g->n, *outdeg = calloc(n, sizeof(int)), *q = malloc(n * sizeof(int)), h = 0, t = 0, k = 0;
    Graph r; g_init(&r, n, g->m);
    for (int u = 0; u < n; u++) for (int e = g->head[u]; e != -1; e = g->next[e]) { outdeg[u]++; g_add(&r, g->to[e], u, 1); }
    char *safe = calloc(n, 1);
    for (int u = 0; u < n; u++) if (!outdeg[u]) q[t++] = u;
    while (h < t) { int u = q[h++]; safe[u] = 1; for (int e = r.head[u]; e != -1; e = r.next[e]) if (--outdeg[r.to[e]] == 0) q[t++] = r.to[e]; }
    for (int u = 0; u < n; u++) if (safe[u]) out[k++] = u;
    free(outdeg); free(q); free(safe); g_free(&r);
    return k;
}

int main(void)
{
    static char reach[30][30];
    for (int it = 0; it < 2000; it++) {
        int n = rnd(1, 30), m = rnd(0, 45);
        Graph g;
        g_random(&g, n, m, 1, 0, 1, 1);
        int a[30], b[30];
        int ka = safe_a(&g, a), kb = safe_b(&g, b);
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) reach[i][j] = 0;
        for (int u = 0; u < n; u++) for (int e = g.head[u]; e != -1; e = g.next[e]) reach[u][g.to[e]] = 1;
        for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) if (reach[i][k]) for (int j = 0; j < n; j++) if (reach[k][j]) reach[i][j] = 1;
        int want[30], kw = 0;
        for (int u = 0; u < n; u++) {
            int bad = reach[u][u];
            for (int v = 0; v < n && !bad; v++) if (reach[u][v] && reach[v][v]) bad = 1;
            if (!bad) want[kw++] = u;
        }
        assert(ka == kw && kb == kw);
        for (int i = 0; i < kw; i++) assert(a[i] == want[i] && b[i] == want[i]);
        g_free(&g);
    }
    printf("p13 OK\n");
    return 0;
}
