/* Example 07: UNION-FIND (Disjoint Set Union, DSU).
 *
 * Keeps track of which elements are in the same group, with two operations:
 *   find(x)      -> the representative ("leader") of x's group
 *   unite(a, b)  -> merge the two groups
 * Each group is a tree of parent pointers; the root is the leader.
 * Two tricks make it almost O(1) per operation (inverse Ackermann, alpha(n) <= 4):
 *   PATH COMPRESSION: after find(x), point everything on the path straight at the root
 *   UNION BY SIZE:    hang the smaller tree under the larger one
 * Real life: friend circles merging at a party; "are these two computers on the
 * same network?"; merging duplicate customer records.
 * Demo: random operations vs a brute-force "label array", plus how tall the trees
 * get with and without the two tricks.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

typedef struct { int *parent, *size; int groups; } DSU;

DSU dsu_new(int n)
{
    DSU d = {malloc(n * sizeof(int)), malloc(n * sizeof(int)), n};
    for (int i = 0; i < n; i++) { d.parent[i] = i; d.size[i] = 1; }
    return d;
}
int dsu_find(DSU *d, int x)
{
    int root = x;
    while (d->parent[root] != root) root = d->parent[root];
    while (d->parent[x] != root) { int nx = d->parent[x]; d->parent[x] = root; x = nx; }   /* compress */
    return root;
}
int dsu_unite(DSU *d, int a, int b)                    /* 1 if they were in different groups */
{
    a = dsu_find(d, a); b = dsu_find(d, b);
    if (a == b) return 0;
    if (d->size[a] < d->size[b]) { int t = a; a = b; b = t; }
    d->parent[b] = a;                                  /* small under big */
    d->size[a] += d->size[b];
    d->groups--;
    return 1;
}
void dsu_free(DSU *d) { free(d->parent); free(d->size); }

/* naive DSU: no tricks, always hang a under b - to show how deep it gets */
static int naive_depth_after_chain(int n)
{
    int *p = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) p[i] = i;
    for (int i = 1; i < n; i++) { int a = i - 1; while (p[a] != a) a = p[a]; p[a] = i; }   /* chain 0->1->2->... */
    int depth = 0;
    for (int x = 0; p[x] != x; x = p[x]) depth++;
    free(p);
    return depth;
}

int main(void)
{
    int n = 2000;
    DSU d = dsu_new(n);
    int *label = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) label[i] = i;
    for (int it = 0; it < 20000; it++) {
        int a = rnd(0, n - 1), b = rnd(0, n - 1);
        if (rnd(0, 9) == 0) {                          /* 1 in 10 ops is a union, so many groups survive */
            int merged = dsu_unite(&d, a, b);
            assert(merged == (label[a] != label[b]));
            if (merged) { int from = label[b], to = label[a]; for (int i = 0; i < n; i++) if (label[i] == from) label[i] = to; }
        } else assert((dsu_find(&d, a) == dsu_find(&d, b)) == (label[a] == label[b]));
    }
    int distinct = 0;
    for (int i = 0; i < n; i++) distinct += dsu_find(&d, i) == i;
    assert(distinct == d.groups);
    printf("random ops OK, %d groups left\n", d.groups);
    dsu_free(&d); free(label);

    printf("without tricks, a chain of 10000 unions has depth %d; ", naive_depth_after_chain(10000));
    d = dsu_new(10000);
    for (int i = 1; i < 10000; i++) dsu_unite(&d, i - 1, i);
    int maxd = 0;
    for (int i = 0; i < 10000; i++) { int k = 0; for (int x = i; d.parent[x] != x; x = d.parent[x]) k++; if (k > maxd) maxd = k; }
    printf("with union by size: depth %d\n", maxd);
    assert(maxd <= 1);
    dsu_free(&d);
    return 0;
}
