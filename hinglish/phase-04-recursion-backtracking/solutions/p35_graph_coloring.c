/* Problem 35: m-colouring. Kya graph ke vertices ko zyada se zyada
 *             m rangon se aise ranga ja sakta hai ki paas ke vertices alag hon?
 * Backtracking: vertex v ko pehle aise rang se rango jo kisi range
 * padosi ne use na kiya ho; recurse; fail par undo.
 * Pruning/kram: vertices ko ghatti degree ke kram mein rango.
 * Saari m^V colourings par brute force se cross-check kiya.
 */
#include <stdio.h>
#include <assert.h>
#include "common_rand.h"

#define MV 8
static int V, adj[MV][MV], color[MV], order[MV];

static int ok(int v, int c)
{
    for (int u = 0; u < V; u++) if (adj[v][u] && color[u] == c) return 0;
    return 1;
}

int color_graph(int i, int m)
{
    if (i == V) return 1;
    int v = order[i];
    for (int c = 1; c <= m; c++) {
        if (!ok(v, c)) continue;
        color[v] = c;
        if (color_graph(i + 1, m)) return 1;
        color[v] = 0;
    }
    return 0;
}

int solve(int m)
{
    int deg[MV];
    for (int v = 0; v < V; v++) { color[v] = 0; deg[v] = 0; order[v] = v; for (int u = 0; u < V; u++) deg[v] += adj[v][u]; }
    for (int i = 0; i < V; i++) for (int j = i + 1; j < V; j++)
        if (deg[order[j]] > deg[order[i]]) { int t = order[i]; order[i] = order[j]; order[j] = t; }
    return color_graph(0, m);
}

int brute(int m)
{
    int total = 1;
    for (int i = 0; i < V; i++) total *= m;
    for (int code = 0; code < total; code++) {
        int c[MV], x = code, good = 1;
        for (int v = 0; v < V; v++) { c[v] = x % m; x /= m; }
        for (int a = 0; a < V && good; a++) for (int b = a + 1; b < V; b++) if (adj[a][b] && c[a] == c[b]) { good = 0; break; }
        if (good) return 1;
    }
    return 0;
}

int main(void)
{
    V = 4;                                  /* ek chord wala 4-cycle: 3 rang chahiye */
    int e[][2] = { {0, 1}, {1, 2}, {2, 3}, {3, 0}, {0, 2} };
    for (int i = 0; i < 5; i++) adj[e[i][0]][e[i][1]] = adj[e[i][1]][e[i][0]] = 1;
    assert(!solve(2) && solve(3));
    for (int t = 0; t < 300; t++) {
        V = rnd_range(1, MV);
        for (int a = 0; a < V; a++) for (int b = 0; b < V; b++) adj[a][b] = 0;
        for (int a = 0; a < V; a++) for (int b = a + 1; b < V; b++) if (rnd_range(0, 2) == 0) adj[a][b] = adj[b][a] = 1;
        int m = rnd_range(1, 4);
        int r = solve(m);
        assert(r == brute(m));
        if (r) for (int a = 0; a < V; a++) for (int b = 0; b < V; b++) if (adj[a][b]) assert(color[a] != color[b]);
    }
    printf("p35 OK\n");
    return 0;
}
