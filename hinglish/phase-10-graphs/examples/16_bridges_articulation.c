/* Example 16: Undirected graph ke BRIDGES aur ARTICULATION POINTS.
 *   bridge             = aisi edge jise hatane se graph disconnect hota hai
 *   articulation point = aisa vertex jise hatane se graph disconnect hota hai
 * Ek DFS (Tarjan ka low-link): tin[u] = discovery time,
 *   low[u] = u ke DFS subtree se EK back edge use karke pahunchne laayak sabse chhota tin.
 *   tree edge u-v BRIDGE hai           agar aur sirf agar low[v] >  tin[u]   (v ka subtree v ke upar nahi chadh sakta)
 *   u (root nahi) ARTICULATION pt hai  agar aur sirf agar kisi child v ka low[v] >= tin[u]
 *   root articulation point hai        agar aur sirf agar uske 2+ DFS children hon
 * Jis edge se aaye use EDGE ID (e ^ 1) se chhodo, taaki parallel edges chalein.
 * Asli zindagi: power grid, computer network, ya road map mein failure ke single points
 * ("agar yeh pul gira, shehar kat jaayega").
 * Brute force se jaancha: har edge / vertex hatao aur components gino.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/graph.h"

static int *tin, *low, timer;
static char *is_bridge, *is_art;

static void dfs(const Graph *g, int u, int in_edge)
{
    tin[u] = low[u] = timer++;
    int children = 0;
    for (int e = g->head[u]; e != -1; e = g->next[e]) {
        if ((e ^ 1) == in_edge) continue;              /* usi edge se wapas mat jao */
        int v = g->to[e];
        if (tin[v] >= 0) { if (tin[v] < low[u]) low[u] = tin[v]; continue; }   /* back edge */
        dfs(g, v, e);
        children++;
        if (low[v] < low[u]) low[u] = low[v];
        if (low[v] > tin[u]) is_bridge[e / 2] = 1;
        if (in_edge != -1 && low[v] >= tin[u]) is_art[u] = 1;
    }
    if (in_edge == -1 && children >= 2) is_art[u] = 1;
}

void find_cut(const Graph *g)
{
    int n = g->n;
    tin = malloc(n * sizeof(int)); low = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) tin[i] = -1;
    timer = 0;
    for (int u = 0; u < n; u++) if (tin[u] < 0) dfs(g, u, -1);
    free(tin); free(low);
}

static int components(const Graph *g, int skip_edge, int skip_vertex)
{
    int n = g->n, c = 0, *st = malloc((g->m + 1) * sizeof(int));
    char *seen = calloc(n, 1);
    for (int s = 0; s < n; s++) {
        if (seen[s] || s == skip_vertex) continue;
        c++;
        int top = 0; st[top++] = s; seen[s] = 1;
        while (top) {
            int u = st[--top];
            for (int e = g->head[u]; e != -1; e = g->next[e]) {
                int v = g->to[e];
                if (e / 2 == skip_edge || v == skip_vertex || seen[v]) continue;
                seen[v] = 1; st[top++] = v;
            }
        }
    }
    free(st); free(seen);
    return c;
}

int main(void)
{
    for (int it = 0; it < 500; it++) {
        int n = rnd(1, 25), m = rnd(0, 35);
        Graph g;
        g_random(&g, n, m, 0, 0, 1, 1);
        is_bridge = calloc(g.m / 2 + 1, 1); is_art = calloc(n, 1);
        find_cut(&g);
        int base = components(&g, -1, -1);
        for (int k = 0; k < g.m / 2; k++) assert(is_bridge[k] == (components(&g, k, -1) > base));
        for (int v = 0; v < n; v++) {
            int c = components(&g, -1, v);
            int isolated = 1;                          /* akela vertex hatana poora component hata deta hai */
            for (int e = g.head[v]; e != -1; e = g.next[e]) if (g.to[e] != v) isolated = 0;
            int want = c > base - isolated;
            assert(is_art[v] == want);
        }
        free(is_bridge); free(is_art); g_free(&g);
    }
    printf("bridges and articulation points OK\n");
    return 0;
}
