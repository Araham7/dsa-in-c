/* प्रश्न 03: n x n ADJACENCY MATRIX से connected components ("provinces") की
 *             संख्या (isConnected[i][j] = 1 अगर i और j सीधे जुड़े हैं)।
 *   (a) matrix पर DFS: O(n^2)   (b) union-find
 * साथ में: हर component का आकार, और vertices की ऐसी जोड़ियों की संख्या जो
 * एक दूसरे तक नहीं पहुँच सकतीं = components पर size * (n - size) / 2 का योग।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

#define MAXN 120
static char adj[MAXN][MAXN];

static void dfs(int n, int u, int *comp, int c) { comp[u] = c; for (int v = 0; v < n; v++) if (adj[u][v] && comp[v] < 0) dfs(n, v, comp, c); }
int components_dfs(int n, int *comp) { int c = 0; for (int i = 0; i < n; i++) comp[i] = -1; for (int i = 0; i < n; i++) if (comp[i] < 0) dfs(n, i, comp, c++); return c; }

static int find(int *p, int x) { while (p[x] != x) x = p[x] = p[p[x]]; return x; }
int components_dsu(int n)
{
    int p[MAXN], c = n;
    for (int i = 0; i < n; i++) p[i] = i;
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (adj[i][j]) { int a = find(p, i), b = find(p, j); if (a != b) { p[a] = b; c--; } }
    return c;
}

long long unreachable_pairs(int n, const int *comp, int ncomp)
{
    long long size[MAXN] = {0}, s = 0;
    for (int i = 0; i < n; i++) size[comp[i]]++;
    for (int k = 0; k < ncomp; k++) s += size[k] * (n - size[k]);
    return s / 2;                                      /* हर जोड़ी दोनों ओर से गिनी गई */
}

int main(void)
{
    int comp[MAXN];
    for (int it = 0; it < 300; it++) {
        int n = rnd(1, MAXN), density = rnd(0, 40);
        for (int i = 0; i < n; i++) { adj[i][i] = 1; for (int j = i + 1; j < n; j++) adj[i][j] = adj[j][i] = rnd(0, 999) < density; }
        int c = components_dfs(n, comp);
        assert(c == components_dsu(n));
        long long want = 0;                            /* brute: Floyd-Warshall-style reachability */
        static char reach[MAXN][MAXN];
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) reach[i][j] = adj[i][j];
        for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) if (reach[i][k]) for (int j = 0; j < n; j++) if (reach[k][j]) reach[i][j] = 1;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) want += !reach[i][j];
        assert(unreachable_pairs(n, comp, c) == want);
    }
    printf("p03 OK\n");
    return 0;
}
