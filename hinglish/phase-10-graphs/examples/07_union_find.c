/* Example 07: UNION-FIND (Disjoint Set Union, DSU).
 *
 * Track karta hai kaunse elements same group mein hain, do operations ke saath:
 *   find(x)      -> x ke group ka pratinidhi ("leader")
 *   unite(a, b)  -> do groups merge karo
 * Har group parent pointers ka tree hai; root leader hai.
 * Do tricks ise har operation lagbhag O(1) banaati hain (inverse Ackermann, alpha(n) <= 4):
 *   PATH COMPRESSION: find(x) ke baad, path ki har cheez ko seedha root ki taraf point karo
 *   UNION BY SIZE:    chhote tree ko bade ke neeche latkao
 * Asli zindagi: party mein dost-mandaliyon ka milna; "kya yeh do computers same
 * network par hain?"; duplicate customer records merge karna.
 * Demo: brute-force "label array" ke khilaaf random operations, plus do tricks ke saath aur
 * unke bina trees kitne lambe hote hain.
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
    while (d->parent[x] != root) { int nx = d->parent[x]; d->parent[x] = root; x = nx; }   /* compress karo */
    return root;
}
int dsu_unite(DSU *d, int a, int b)                    /* agar woh alag groups mein the to 1 */
{
    a = dsu_find(d, a); b = dsu_find(d, b);
    if (a == b) return 0;
    if (d->size[a] < d->size[b]) { int t = a; a = b; b = t; }
    d->parent[b] = a;                                  /* chhota bade ke neeche */
    d->size[a] += d->size[b];
    d->groups--;
    return 1;
}
void dsu_free(DSU *d) { free(d->parent); free(d->size); }

/* naive DSU: koi tricks nahi, hamesha a ko b ke neeche latkao - dikhaane ke liye ki kitna gehra hota hai */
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
        if (rnd(0, 9) == 0) {                          /* 10 mein se 1 op union hai, isliye kai groups bachte hain */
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
