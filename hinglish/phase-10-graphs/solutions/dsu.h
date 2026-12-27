/* dsu.h - path compression aur union by size ke saath union-find.
 *   DSU d = dsu_new(n); dsu_find(&d, x); dsu_unite(&d, a, b) -> merge hua to 1; d.groups; dsu_free(&d);
 */
#ifndef DSU_H
#define DSU_H
#include <stdlib.h>

typedef struct { int *p, *sz; int groups; } DSU;

static inline DSU dsu_new(int n)
{
    DSU d = {malloc((n > 0 ? n : 1) * sizeof(int)), malloc((n > 0 ? n : 1) * sizeof(int)), n};
    for (int i = 0; i < n; i++) { d.p[i] = i; d.sz[i] = 1; }
    return d;
}
static inline int dsu_find(DSU *d, int x)
{
    int r = x;
    while (d->p[r] != r) r = d->p[r];
    while (d->p[x] != r) { int nx = d->p[x]; d->p[x] = r; x = nx; }
    return r;
}
static inline int dsu_unite(DSU *d, int a, int b)
{
    a = dsu_find(d, a); b = dsu_find(d, b);
    if (a == b) return 0;
    if (d->sz[a] < d->sz[b]) { int t = a; a = b; b = t; }
    d->p[b] = a; d->sz[a] += d->sz[b]; d->groups--;
    return 1;
}
static inline void dsu_free(DSU *d) { free(d->p); free(d->sz); }
#endif
