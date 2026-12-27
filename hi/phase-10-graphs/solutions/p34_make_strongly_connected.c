/* प्रश्न 34: कम से कम कितनी one-way सड़कें जोड़ें ताकि हर शहर हर दूसरे
 *             शहर तक पहुँच सके।
 * Graph को उसके SCC DAG में condense करें (Tarjan)। मान लीजिए S = बिना
 * incoming edges वाले SCCs (sources) की संख्या, T = बिना outgoing edges वाले (sinks)।
 *   answer = 0 अगर सिर्फ़ एक SCC हो, वरना max(S, T)
 * (हर नई edge अधिकतम एक source और एक sink ठीक कर सकती है।)
 * छोटे graphs पर brute force से जाँचा: 0, 1, 2, ... edges जोड़कर देखें।
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "graph.h"

static int *tin, *low, *stk, *comp, top, timer, ncomp;
static char *on;
static void tarjan(const Graph *g, int u)
{
    tin[u] = low[u] = timer++; stk[top++] = u; on[u] = 1;
    for (int e = g->head[u]; e != -1; e = g->next[e]) {
        int v = g->to[e];
        if (tin[v] < 0) { tarjan(g, v); if (low[v] < low[u]) low[u] = low[v]; }
        else if (on[v] && tin[v] < low[u]) low[u] = tin[v];
    }
    if (low[u] == tin[u]) { int v; do { v = stk[--top]; on[v] = 0; comp[v] = ncomp; } while (v != u); ncomp++; }
}

int edges_to_add(const Graph *g)
{
    int n = g->n;
    tin = malloc(n * sizeof(int)); low = malloc(n * sizeof(int)); stk = malloc(n * sizeof(int)); comp = malloc(n * sizeof(int)); on = calloc(n, 1);
    for (int i = 0; i < n; i++) tin[i] = -1;
    top = timer = ncomp = 0;
    for (int u = 0; u < n; u++) if (tin[u] < 0) tarjan(g, u);
    int ans = 0;
    if (ncomp > 1) {
        char *has_in = calloc(ncomp, 1), *has_out = calloc(ncomp, 1);
        for (int u = 0; u < n; u++) for (int e = g->head[u]; e != -1; e = g->next[e])
            if (comp[u] != comp[g->to[e]]) { has_out[comp[u]] = 1; has_in[comp[g->to[e]]] = 1; }
        int S = 0, T = 0;
        for (int c = 0; c < ncomp; c++) { S += !has_in[c]; T += !has_out[c]; }
        ans = S > T ? S : T;
        free(has_in); free(has_out);
    }
    free(tin); free(low); free(stk); free(comp); free(on);
    return ans;
}

static int strongly(int n, char r[][6])               /* r एक adjacency matrix है; क्या यह strongly connected है? */
{
    char c[6][6];
    memcpy(c, r, sizeof c);
    for (int i = 0; i < n; i++) c[i][i] = 1;
    for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) if (c[i][k]) for (int j = 0; j < n; j++) if (c[k][j]) c[i][j] = 1;
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (!c[i][j]) return 0;
    return 1;
}
static int brute(int n, char r[][6], int budget, int from)   /* क्या हम इसे <= budget और edges से ठीक कर सकते हैं? */
{
    if (strongly(n, r)) return 1;
    if (!budget) return 0;
    for (int p = from; p < n * n; p++) {
        int i = p / n, j = p % n;
        if (r[i][j] || i == j) continue;
        r[i][j] = 1;
        int ok = brute(n, r, budget - 1, p + 1);
        r[i][j] = 0;
        if (ok) return 1;
    }
    return 0;
}

int main(void)
{
    for (int it = 0; it < 800; it++) {
        int n = rnd(1, 5), m = rnd(0, 7);
        Graph g;
        g_random(&g, n, m, 1, 1, 1, 1);
        char r[6][6] = {{0}};
        for (int u = 0; u < n; u++) for (int e = g.head[u]; e != -1; e = g.next[e]) r[u][g.to[e]] = 1;
        int got = edges_to_add(&g), want = 0;
        while (!brute(n, r, want, 0)) want++;
        assert(got == want);
        g_free(&g);
    }
    printf("p34 OK\n");
    return 0;
}
