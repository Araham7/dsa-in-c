/* Problem 32: Network mein critical connections = BRIDGES: links jinke fail hone se
 *             network bant jaata hai. Unhe sorted return karo (u < v, phir u, v se).
 * Tarjan low-link, ITERATIVE (explicit stack) taaki 100,000-server chain
 * C call stack ko overflow na kare.  Tree edge u-v ke liye low[v] > tin[u] -> bridge.
 * Iske khilaaf jaancha: har edge hatao, components gino.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "graph.h"

typedef struct { int u, v; } P;
static int cmpP(const void *a, const void *b) { const P *x = a, *y = b; return x->u != y->u ? x->u - y->u : x->v - y->v; }

int bridges(const Graph *g, P *out)                    /* sirf g_add2 se bana graph */
{
    int n = g->n, k = 0, timer = 0;
    int *tin = malloc(n * sizeof(int)), *low = malloc(n * sizeof(int)), *it = malloc(n * sizeof(int));
    int *stv = malloc(n * sizeof(int)), *ste = malloc(n * sizeof(int));   /* (vertex, usme ghusne ke liye use hui edge) ka stack */
    for (int i = 0; i < n; i++) tin[i] = -1;
    for (int s = 0; s < n; s++) {
        if (tin[s] >= 0) continue;
        int top = 0;
        stv[top] = s; ste[top] = -1; top++;
        tin[s] = low[s] = timer++; it[s] = g->head[s];
        while (top) {
            int u = stv[top - 1], in_e = ste[top - 1];
            if (it[u] != -1) {
                int e = it[u];
                it[u] = g->next[e];
                if ((e ^ 1) == in_e) continue;         /* jis edge se aaye */
                int v = g->to[e];
                if (tin[v] >= 0) { if (tin[v] < low[u]) low[u] = tin[v]; }   /* back edge */
                else { tin[v] = low[v] = timer++; it[v] = g->head[v]; stv[top] = v; ste[top] = e; top++; }
            } else {                                   /* u khatam: apne parent ko report karo */
                top--;
                if (top) {
                    int p = stv[top - 1];
                    if (low[u] < low[p]) low[p] = low[u];
                    if (low[u] > tin[p]) { out[k].u = p < u ? p : u; out[k].v = p < u ? u : p; k++; }
                }
            }
        }
    }
    qsort(out, k, sizeof(P), cmpP);
    free(tin); free(low); free(it); free(stv); free(ste);
    return k;
}

static int components_without(const Graph *g, int skip)
{
    int n = g->n, c = 0, *st = malloc((g->m + 1) * sizeof(int));
    char *seen = calloc(n, 1);
    for (int s = 0; s < n; s++) {
        if (seen[s]) continue;
        c++;
        int top = 0; st[top++] = s; seen[s] = 1;
        while (top) { int u = st[--top]; for (int e = g->head[u]; e != -1; e = g->next[e]) if (e / 2 != skip && !seen[g->to[e]]) { seen[g->to[e]] = 1; st[top++] = g->to[e]; } }
    }
    free(st); free(seen);
    return c;
}

int main(void)
{
    Graph g;
    g_init(&g, 4, 8);
    g_add2(&g, 0, 1, 1); g_add2(&g, 1, 2, 1); g_add2(&g, 2, 0, 1); g_add2(&g, 1, 3, 1);
    P out[200];
    assert(bridges(&g, out) == 1 && out[0].u == 1 && out[0].v == 3);
    g_free(&g);
    for (int iter = 0; iter < 500; iter++) {
        int n = rnd(1, 30), m = rnd(0, 40);
        g_random(&g, n, m, 0, 0, 1, 1);
        int k = bridges(&g, out), base = components_without(&g, -1), j = 0;
        P want[200];
        for (int e = 0; e < g.m / 2; e++) if (components_without(&g, e) > base) {
            int a = g.to[2 * e + 1], b = g.to[2 * e];  /* edge 2e a->b jaati hai (to[2e] = b), 2e+1 b->a jaati hai */
            want[j].u = a < b ? a : b; want[j].v = a < b ? b : a; j++;
        }
        qsort(want, j, sizeof(P), cmpP);
        assert(k == j);
        for (int i = 0; i < k; i++) assert(out[i].u == want[i].u && out[i].v == want[i].v);
        g_free(&g);
    }
    Graph chain;                                       /* 200,000-vertex path: har edge bridge hai, recursion ki zaroorat nahi */
    g_init(&chain, 200000, 2 * 200000);
    for (int i = 0; i + 1 < 200000; i++) g_add2(&chain, i, i + 1, 1);
    P *big = malloc(200000 * sizeof(P));
    assert(bridges(&chain, big) == 199999);
    free(big); g_free(&chain);
    printf("p32 OK\n");
    return 0;
}
