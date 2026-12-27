/* flow.h - DINIC ke algorithm se max flow, edges arrays mein (graph.h jaisa).
 *   Flow f; flow_init(&f, n, max_edges); flow_add(&f, u, v, cap);
 *   long long F = flow_max(&f, s, t);    flow_free(&f);
 * Har edge e ka capacity 0 wala ek REVERSE edge e ^ 1 hota hai; e par flow bhejna
 * e ^ 1 mein capacity jodta hai (isi tarah flow baad mein "undo" ho sakta hai).
 * flow_max ke baad, residual graph mein s se ab bhi pahunchne laayak vertices
 * MINIMUM CUT ki source side hain: flow_reach[v] == 1.
 */
#ifndef FLOW_H
#define FLOW_H
#include <stdlib.h>
#include <string.h>

typedef struct { int n, m, *head, *nxt, *to, *level, *it; long long *cap; char *reach; } Flow;

static inline void flow_init(Flow *f, int n, int maxe)
{
    f->n = n; f->m = 0;
    f->head = malloc(n * sizeof(int)); memset(f->head, -1, n * sizeof(int));
    f->nxt = malloc(2 * maxe * sizeof(int)); f->to = malloc(2 * maxe * sizeof(int));
    f->cap = malloc(2 * maxe * sizeof(long long));
    f->level = malloc(n * sizeof(int)); f->it = malloc(n * sizeof(int)); f->reach = calloc(n, 1);
}
static inline void flow_add(Flow *f, int u, int v, long long c)
{
    f->to[f->m] = v; f->cap[f->m] = c; f->nxt[f->m] = f->head[u]; f->head[u] = f->m++;
    f->to[f->m] = u; f->cap[f->m] = 0; f->nxt[f->m] = f->head[v]; f->head[v] = f->m++;   /* reverse edge */
}
static inline int flow_bfs(Flow *f, int s, int t)       /* level graph: residual graph mein s se doori */
{
    int *q = malloc(f->n * sizeof(int)), h = 0, tl = 0;
    for (int i = 0; i < f->n; i++) f->level[i] = -1;
    f->level[s] = 0; q[tl++] = s;
    while (h < tl) {
        int u = q[h++];
        for (int e = f->head[u]; e != -1; e = f->nxt[e])
            if (f->cap[e] > 0 && f->level[f->to[e]] < 0) { f->level[f->to[e]] = f->level[u] + 1; q[tl++] = f->to[e]; }
    }
    free(q);
    return f->level[t] >= 0;
}
static inline long long flow_dfs(Flow *f, int u, int t, long long pushed)   /* level-badhte edges par push karo */
{
    if (u == t || !pushed) return pushed;
    for (int *e = &f->it[u]; *e != -1; *e = f->nxt[*e]) {   /* it[u] dead edges yaad rakhta hai ("current arc") */
        int v = f->to[*e];
        if (f->cap[*e] <= 0 || f->level[v] != f->level[u] + 1) continue;
        long long got = flow_dfs(f, v, t, pushed < f->cap[*e] ? pushed : f->cap[*e]);
        if (got) { f->cap[*e] -= got; f->cap[*e ^ 1] += got; return got; }
    }
    return 0;
}
static inline long long flow_max(Flow *f, int s, int t)
{
    long long total = 0;
    while (flow_bfs(f, s, t)) {
        memcpy(f->it, f->head, f->n * sizeof(int));
        long long got;
        while ((got = flow_dfs(f, s, t, (long long)4e18))) total += got;
    }
    for (int i = 0; i < f->n; i++) f->reach[i] = f->level[i] >= 0;   /* aakhri BFS t tak nahi pahuncha: yahi cut hai */
    return total;
}
static inline void flow_free(Flow *f) { free(f->head); free(f->nxt); free(f->to); free(f->cap); free(f->level); free(f->it); free(f->reach); }
#endif
