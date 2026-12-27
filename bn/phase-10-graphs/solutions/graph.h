/* graph.h - সাধারণ অ্যারেতে রাখা adjacency-list graph ("forward star")।
 *
 *   Graph g; g_init(&g, n, max_edges);
 *   g_add(&g, u, v, w);          weight w-সহ directed edge u -> v
 *   g_add2(&g, u, v, w);         undirected: দুই দিকই যোগ করে। যদি graph
 *                                শুধু g_add2 দিয়ে তৈরি হয়, edge e আর edge e^1 একই
 *                                রাস্তার দুই দিক (জোড়া 0/1, 2/3, ...)।
 *   for (int e = g.head[u]; e != -1; e = g.next[e]) { int v = g.to[e], w = g.w[e]; ... }
 *   g_free(&g);
 * প্রতিটি edge অ্যারে to[], w[], next[]-এ একটি slot; head[u] হলো u থেকে বেরোনো প্রথম
 * edge। যোগ O(1); edge insertion-এর উল্টো ক্রমে বেরোয়।
 * প্রতি edge-এ malloc নয় - firmware static অ্যারেতে যে layout ব্যবহার করে সেটাই।
 *
 * সাথে: পরীক্ষার জন্য g_random(...), আর "অপৌঁছনীয়"-এর জন্য INF।
 */
#ifndef GRAPH_H
#define GRAPH_H
#include <stdlib.h>
#include "rnd.h"

#define INF (1LL << 60)
typedef struct { int n, m, cap; int *head, *next, *to; long long *w; } Graph;

static inline void g_init(Graph *g, int n, int cap)
{
    g->n = n; g->m = 0; g->cap = cap > 0 ? cap : 1;
    g->head = malloc((n > 0 ? n : 1) * sizeof(int));
    for (int i = 0; i < n; i++) g->head[i] = -1;
    g->next = malloc(g->cap * sizeof(int));
    g->to = malloc(g->cap * sizeof(int));
    g->w = malloc(g->cap * sizeof(long long));
}
static inline void g_add(Graph *g, int u, int v, long long w)
{
    if (g->m == g->cap) {                           /* দরকার হলে বাড়াও */
        g->cap *= 2;
        g->next = realloc(g->next, g->cap * sizeof(int));
        g->to = realloc(g->to, g->cap * sizeof(int));
        g->w = realloc(g->w, g->cap * sizeof(long long));
    }
    g->to[g->m] = v; g->w[g->m] = w;
    g->next[g->m] = g->head[u];
    g->head[u] = g->m++;
}
static inline void g_add2(Graph *g, int u, int v, long long w) { g_add(g, u, v, w); g_add(g, v, u, w); }
static inline void g_free(Graph *g) { free(g->head); free(g->next); free(g->to); free(g->w); }

/* random graph: n-টি node, m-টি edge ('simple' না হলে self-loop/duplicate চলবে), weight [wlo, whi]-এ */
static inline void g_random(Graph *g, int n, int m, int directed, int simple, int wlo, int whi)
{
    g_init(g, n, directed ? m : 2 * m);
    char *seen = simple ? calloc((size_t)n * n, 1) : NULL;
    for (int k = 0, tries = 0; k < m && tries < 50 * m + 100; tries++) {
        int u = rnd(0, n - 1), v = rnd(0, n - 1);
        if (simple && (u == v || seen[(size_t)u * n + v])) continue;
        if (simple) { seen[(size_t)u * n + v] = 1; if (!directed) seen[(size_t)v * n + u] = 1; }
        int w = rnd(wlo, whi);
        if (directed) g_add(g, u, v, w); else g_add2(g, u, v, w);
        k++;
    }
    free(seen);
}
#endif
