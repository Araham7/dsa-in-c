/* प्रश्न 19: Evaluate division। Equations a / b = k दिए हैं, queries x / y का उत्तर दें
 *             (या -1.0 अगर तय न हो सके)।
 *   a/b = 2, b/c = 3:   a/c = 6, b/a = 0.5, a/e = -1, x/x = -1 (x अज्ञात)
 * WEIGHTED union-find: हर variable weight[x] = x / parent(x) रखता है।
 * find() paths compress करता है और रास्ते में weights गुणा करता है, इसलिए
 * find(x) के बाद, weight[x] = x / root।  फिर x / y = weight[x] / weight[y] अगर दोनों का
 * root समान हो।  Unite a / b = k: roots ra, rb; parent[ra] = rb set करें जहाँ
 * weight[ra] = k * weight[b] / weight[a].
 * Ratios के graph पर BFS से जाँचा गया (edge a->b weight k, b->a 1/k)।
 */
#include <stdio.h>
#include <math.h>
#include <assert.h>
#include "rnd.h"

#define MAXV 30
static int par[MAXV];
static double wt[MAXV];

static int find(int x)
{
    if (par[x] == x) return x;
    int root = find(par[x]);
    wt[x] *= wt[par[x]];                               /* x/parent * parent/root = x/root */
    par[x] = root;
    return root;
}
static void unite(int a, int b, double k)              /* a / b = k */
{
    int ra = find(a), rb = find(b);
    if (ra == rb) return;
    par[ra] = rb;
    wt[ra] = k * wt[b] / wt[a];                        /* ra/rb = (a/wt[a]) / (b/wt[b]) जहाँ a = k b */
}
static double query(int x, int y, const char *known)
{
    if (!known[x] || !known[y] || find(x) != find(y)) return -1.0;
    return wt[x] / wt[y];
}

int main(void)
{
    char known[MAXV] = {0};
    for (int i = 0; i < MAXV; i++) { par[i] = i; wt[i] = 1.0; }
    unite(0, 1, 2.0); unite(1, 2, 3.0); known[0] = known[1] = known[2] = 1;
    assert(fabs(query(0, 2, known) - 6.0) < 1e-9 && fabs(query(1, 0, known) - 0.5) < 1e-9 && query(0, 4, known) == -1.0 && query(9, 9, known) == -1.0);
    for (int it = 0; it < 2000; it++) {
        int n = rnd(2, MAXV), m = rnd(0, n);
        double val[MAXV];
        for (int i = 0; i < n; i++) { par[i] = i; wt[i] = 1.0; known[i] = 0; val[i] = rnd(1, 50); }   /* छिपे सच्चे मान */
        double adj[MAXV][MAXV];
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) adj[i][j] = 0;
        for (int e = 0; e < m; e++) {
            int a = rnd(0, n - 1), b = rnd(0, n - 1);
            double k = val[a] / val[b];
            unite(a, b, k); known[a] = known[b] = 1;
            adj[a][b] = k; adj[b][a] = 1 / k;
        }
        for (int q = 0; q < 30; q++) {
            int x = rnd(0, n - 1), y = rnd(0, n - 1);
            double want = -1.0;                        /* edges के साथ गुणा करता BFS */
            if (known[x] && known[y]) {
                double r[MAXV]; int seen[MAXV] = {0}, qu[MAXV], h = 0, t = 0;
                r[x] = 1; seen[x] = 1; qu[t++] = x;
                while (h < t) { int u = qu[h++]; for (int v = 0; v < n; v++) if (adj[u][v] > 0 && !seen[v]) { seen[v] = 1; r[v] = r[u] / adj[u][v]; qu[t++] = v; } }
                if (seen[y]) want = 1 / r[y];          /* r[v] = v / x, इसलिए x / y = 1 / r[y] */
            }
            double got = query(x, y, known);
            if (want < 0) assert(got == -1.0);
            else assert(fabs(got - want) < 1e-6 * want);
        }
    }
    printf("p19 OK\n");
    return 0;
}
