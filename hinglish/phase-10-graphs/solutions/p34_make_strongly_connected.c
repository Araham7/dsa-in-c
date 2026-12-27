/* Problem 34: Kam se kam kitni one-way sadkein JODEIN taaki har shehar har doosre
 *             shehar tak pahunch sake.
 * Graph ko uske SCC DAG mein condense karo (Tarjan). Maan lo S = bina
 * incoming edges wale SCCs (sources) ki sankhya, T = bina outgoing edges wale (sinks).
 *   answer = 0 agar sirf ek SCC ho, warna max(S, T)
 * (Har nayi edge zyada se zyada ek source aur ek sink theek kar sakti hai.)
 * Chhote graphs par brute force se jaancha: 0, 1, 2, ... edges jodkar dekho.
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

static int strongly(int n, char r[][6])               /* r ek adjacency matrix hai; kya yeh strongly connected hai? */
{
    char c[6][6];
    memcpy(c, r, sizeof c);
    for (int i = 0; i < n; i++) c[i][i] = 1;
    for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) if (c[i][k]) for (int j = 0; j < n; j++) if (c[k][j]) c[i][j] = 1;
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (!c[i][j]) return 0;
    return 1;
}
static int brute(int n, char r[][6], int budget, int from)   /* kya hum ise <= budget aur edges se theek kar sakte hain? */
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
