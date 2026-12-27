/* उदाहरण 16: Undirected graph के BRIDGES और ARTICULATION POINTS।
 *   bridge             = ऐसी edge जिसे हटाने से graph disconnect होता है
 *   articulation point = ऐसा vertex जिसे हटाने से graph disconnect होता है
 * एक DFS (Tarjan का low-link): tin[u] = discovery time,
 *   low[u] = u के DFS subtree से एक back edge इस्तेमाल करके पहुँचने लायक सबसे छोटा tin।
 *   tree edge u-v BRIDGE है           अगर और सिर्फ़ अगर low[v] >  tin[u]   (v का subtree v के ऊपर नहीं चढ़ सकता)
 *   u (root नहीं) ARTICULATION pt है  अगर और सिर्फ़ अगर किसी child v का low[v] >= tin[u]
 *   root articulation point है        अगर और सिर्फ़ अगर उसके 2+ DFS children हों
 * जिस edge से आए उसे EDGE ID (e ^ 1) से छोड़ें, ताकि parallel edges चलें।
 * असल ज़िंदगी: power grid, computer network, या road map में failure के single points
 * ("अगर यह पुल गिरा, शहर कट जाएगा")।
 * Brute force से जाँचा: हर edge / vertex हटाएँ और components गिनें।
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
        if ((e ^ 1) == in_edge) continue;              /* उसी edge से वापस न जाएँ */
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
            int isolated = 1;                          /* अकेला vertex हटाना पूरा component हटा देता है */
            for (int e = g.head[v]; e != -1; e = g.next[e]) if (g.to[e] != v) isolated = 0;
            int want = c > base - isolated;
            assert(is_art[v] == want);
        }
        free(is_bridge); free(is_art); g_free(&g);
    }
    printf("bridges and articulation points OK\n");
    return 0;
}
