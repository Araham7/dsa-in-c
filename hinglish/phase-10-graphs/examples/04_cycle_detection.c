/* Example 04: Kya graph mein CYCLE hai?
 *
 * UNDIRECTED: DFS; pehle se visited vertex se milna jo woh edge NAHI hai jisse hum
 *   aaye, cycle hai. (Jis EDGE id se aaye use track karo, taaki parallel edges ginein.)
 * DIRECTED: teen rang.  WHITE = nahi dekha, GRAY = current DFS path par
 *   (recursion stack), BLACK = poori tarah khatam.
 *   GRAY vertex tak edge current path par wapas upar jaati hai = ek cycle.
 *   BLACK vertex tak edge cycle NAHI hai (bas khatam kaam ka doosra raasta).
 * Asli zindagi: operating system mein deadlock "kaun kiska intezaar karta hai"
 * graph mein ek cycle hai; circular #include; ek doosre ko refer karte spreadsheet cells.
 * Iske khilaaf jaancha: directed -> "koi vertex khud tak pahunchta hai" (Floyd-Warshall
 * reachability); undirected -> "E > V - (components ki sankhya)".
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
        if ((e ^ 1) == in_edge) continue;              /* g_add2 edge pairs 2k, 2k+1 par rakhta hai: e^1 ulta hai */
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
        g_random(&g, n, m, 1, 0, 1, 1);                /* directed, self-loops allowed */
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
