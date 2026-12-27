/* उदाहरण 04: क्या graph में CYCLE है?
 *
 * UNDIRECTED: DFS; पहले से visited vertex से मिलना जो वह edge नहीं है जिससे हम
 *   आए, cycle है। (जिस EDGE id से आए उसे track करें, ताकि parallel edges गिनें।)
 * DIRECTED: तीन रंग।  WHITE = नहीं देखा, GRAY = current DFS path पर
 *   (recursion stack), BLACK = पूरी तरह ख़त्म।
 *   GRAY vertex तक edge current path पर वापस ऊपर जाती है = एक cycle।
 *   BLACK vertex तक edge cycle नहीं है (बस ख़त्म काम का दूसरा रास्ता)।
 * असल ज़िंदगी: operating system में deadlock "कौन किसका इंतज़ार करता है"
 * graph में एक cycle है; circular #include; एक दूसरे को refer करते spreadsheet cells।
 * इसके विरुद्ध जाँचा: directed -> "कोई vertex ख़ुद तक पहुँचता है" (Floyd-Warshall
 * reachability); undirected -> "E > V - (components की संख्या)"।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/graph.h"

enum { WHITE, GRAY, BLACK };

static int dir_dfs(const Graph *g, int u, char *col)
{
    col[u] = GRAY;
    for (int e = g->head[u]; e != -1; e = g->next[e]) {
        int v = g->to[e];
        if (col[v] == GRAY) return 1;                  /* back edge */
        if (col[v] == WHITE && dir_dfs(g, v, col)) return 1;
    }
    col[u] = BLACK;
    return 0;
}
int directed_has_cycle(const Graph *g)
{
    char *col = calloc(g->n, 1);
    int found = 0;
    for (int s = 0; s < g->n && !found; s++) if (col[s] == WHITE) found = dir_dfs(g, s, col);
    free(col);
    return found;
}

static int und_dfs(const Graph *g, int u, int in_edge, char *seen)
{
    seen[u] = 1;
    for (int e = g->head[u]; e != -1; e = g->next[e]) {
        if ((e ^ 1) == in_edge) continue;              /* g_add2 edge pairs 2k, 2k+1 पर रखता है: e^1 उल्टा है */
        if (seen[g->to[e]] || und_dfs(g, g->to[e], e, seen)) return 1;
    }
    return 0;
}
int undirected_has_cycle(const Graph *g)
{
    char *seen = calloc(g->n, 1);
    int found = 0;
    for (int s = 0; s < g->n && !found; s++) if (!seen[s]) found = und_dfs(g, s, -1, seen);
    free(seen);
    return found;
}

static int find(int *p, int x) { while (p[x] != x) x = p[x] = p[p[x]]; return x; }

int main(void)
{
    for (int it = 0; it < 500; it++) {
        int n = rnd(1, 25), m = rnd(0, 30);
        Graph g;
        g_random(&g, n, m, 1, 0, 1, 1);                /* directed, self-loops अनुमत */
        char reach[25][25] = {{0}};
        for (int u = 0; u < n; u++) for (int e = g.head[u]; e != -1; e = g.next[e]) reach[u][g.to[e]] = 1;
        for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (reach[i][k] && reach[k][j]) reach[i][j] = 1;
        int want = 0;
        for (int i = 0; i < n; i++) want |= reach[i][i];
        assert(directed_has_cycle(&g) == want);
        g_free(&g);

        g_random(&g, n, rnd(0, n + 2), 0, 0, 1, 1);    /* undirected */
        int *p = malloc(n * sizeof(int)), comps = n;
        for (int i = 0; i < n; i++) p[i] = i;
        for (int e = 0; e < g.m; e += 2) { int a = find(p, g.to[e]), b = find(p, g.to[e + 1]); if (a != b) { p[a] = b; comps--; } }
        assert(undirected_has_cycle(&g) == (g.m / 2 > n - comps));
        free(p); g_free(&g);
    }
    printf("cycle detection OK\n");
    return 0;
}
