/* Example 14: LOWEST COMMON ANCESTOR (LCA) of two nodes u, v: the deepest node
 *             that has both of them in its subtree.
 *   (a) one query, binary tree: recursion - if u and v are found in different
 *       subtrees, this node is the LCA.  O(n).
 *   (b) many queries: BINARY LIFTING. up[j][x] = the 2^j-th ancestor of x.
 *       Lift the deeper node to the same depth, then lift both by the largest
 *       jumps that keep them apart.  O(n log n) preprocessing, O(log n) per query.
 * Real life: the nearest common boss of two employees in an org chart; the
 * common ancestor folder of two file paths; the merge base of two git branches.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/tree_util.h"

/* (a) values are distinct and both present */
const Node *lca_rec(const Node *t, int u, int v)
{
    if (!t || t->val == u || t->val == v) return t;
    const Node *l = lca_rec(t->left, u, v), *r = lca_rec(t->right, u, v);
    if (l && r) return t;                              /* one on each side */
    return l ? l : r;
}

/* (b) binary lifting on a tree given as parent[] (root has parent = itself) */
#define LOG 12
static int up[LOG][2048], depth[2048];

static int depth_of(const int *parent, int x) { int d = 0; while (parent[x] != x) { x = parent[x]; d++; } return d; }

void lift_build(const int *parent, int n)
{
    for (int x = 0; x < n; x++) { up[0][x] = parent[x]; depth[x] = depth_of(parent, x); }
    for (int j = 1; j < LOG; j++) for (int x = 0; x < n; x++) up[j][x] = up[j - 1][up[j - 1][x]];
}
int lift_lca(int u, int v)
{
    if (depth[u] < depth[v]) { int t = u; u = v; v = t; }
    for (int j = LOG - 1; j >= 0; j--) if (depth[u] - (1 << j) >= depth[v]) u = up[j][u];   /* same depth */
    if (u == v) return u;
    for (int j = LOG - 1; j >= 0; j--) if (up[j][u] != up[j][v]) { u = up[j][u]; v = up[j][v]; }
    return up[0][u];
}

static int naive_lca(const int *parent, int u, int v)  /* mark u's ancestors, walk up from v */
{
    static char mark[2048];
    for (int i = 0; i < 2048; i++) mark[i] = 0;
    for (int x = u; ; x = parent[x]) { mark[x] = 1; if (parent[x] == x) break; }
    for (int x = v; ; x = parent[x]) if (mark[x]) return x;
}

int main(void)
{
    int a[] = {3, 5, 1, 6, 2, 0, 8, NIL, NIL, 7, 4};
    Node *t = tree_from_level(a, 11);
    assert(lca_rec(t, 5, 1)->val == 3 && lca_rec(t, 5, 4)->val == 5 && lca_rec(t, 7, 8)->val == 3 && lca_rec(t, 6, 4)->val == 5);
    tree_free(t);

    int parent[2048];
    for (int it = 0; it < 20; it++) {
        int n = rnd(1, 2000);
        parent[0] = 0;
        for (int x = 1; x < n; x++) parent[x] = rnd(0, 3) ? x - 1 : rnd(0, x - 1);   /* deep-ish random trees */
        lift_build(parent, n);
        for (int q = 0; q < 2000; q++) { int u = rnd(0, n - 1), v = rnd(0, n - 1); assert(lift_lca(u, v) == naive_lca(parent, u, v)); }
    }
    printf("LCA (recursive and binary lifting) OK\n");
    return 0;
}
