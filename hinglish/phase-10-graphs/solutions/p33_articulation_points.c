/* Problem 33: Har vertex ke liye, us vertex ko HATANE ke baad graph mein kitne
 *             connected components hain? (Articulation points theek woh
 *             vertices hain jahan yeh sankhya badhti hai.)
 * Low-link DFS ise seedha deta hai. u hatane se u ka apna component
 *     pieces = (u ke DFS children v jinka low[v] >= tin[u]: har aisa subtree kat jaata hai)
 *            + (1 agar u DFS root NAHI hai: u ke upar ka hissa, baaki saare
 *                 children ke saath jo u ke paar chadh sakte hain, saath rehta hai)
 * (akela vertex: 0 pieces - uska component bas gayab ho jaata hai)
 * Baaki components nahi chhue jaate, isliye
 *     answer[u] = total_components - 1 + pieces.
 * Brute force se jaancha: u delete karo, components gino.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "graph.h"

static int *tin, *low, *cut, timer;

static void dfs(const Graph *g, int u, int in_edge)
{
    tin[u] = low[u] = timer++;
    for (int e = g->head[u]; e != -1; e = g->next[e]) {
        if ((e ^ 1) == in_edge) continue;
        int v = g->to[e];
        if (tin[v] >= 0) { if (tin[v] < low[u]) low[u] = tin[v]; continue; }
        dfs(g, v, e);
        if (low[v] < low[u]) low[u] = low[v];
        if (low[v] >= tin[u]) cut[u]++;               /* v ka subtree sirf u par latka hai */
    }
}

void components_after_removal(const Graph *g, int *ans)
{
    int n = g->n, comps = 0;
    tin = malloc(n * sizeof(int)); low = malloc(n * sizeof(int)); cut = calloc(n, sizeof(int));
    char *is_root = calloc(n, 1);
    for (int i = 0; i < n; i++) tin[i] = -1;
    timer = 0;
    for (int s = 0; s < n; s++) if (tin[s] < 0) { comps++; is_root[s] = 1; dfs(g, s, -1); }
    for (int u = 0; u < n; u++) {
        int pieces = cut[u] + (is_root[u] ? 0 : 1);    /* root ke upar kuch nahi hai */
        ans[u] = comps - 1 + pieces;
    }
    free(tin); free(low); free(cut); free(is_root);
}

static int count_without(const Graph *g, int skip)
{
    int n = g->n, c = 0, *st = malloc((g->m + 1) * sizeof(int));
    char *seen = calloc(n, 1);
    for (int s = 0; s < n; s++) {
        if (seen[s] || s == skip) continue;
        c++;
        int top = 0; st[top++] = s; seen[s] = 1;
        while (top) { int u = st[--top]; for (int e = g->head[u]; e != -1; e = g->next[e]) { int v = g->to[e]; if (v != skip && !seen[v]) { seen[v] = 1; st[top++] = v; } } }
    }
    free(st); free(seen);
    return c;
}

int main(void)
{
    for (int it = 0; it < 1000; it++) {
        int n = rnd(1, 25), m = rnd(0, 35);
        Graph g;
        g_random(&g, n, m, 0, 0, 1, 1);
        int ans[25];
        components_after_removal(&g, ans);
        for (int u = 0; u < n; u++) assert(ans[u] == count_without(&g, u));
        g_free(&g);
    }
    printf("p33 OK\n");
    return 0;
}
