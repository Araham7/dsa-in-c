/* Example 14: Do nodes u, v ka LOWEST COMMON ANCESTOR (LCA): sabse gehra node
 *             jiske subtree mein dono hon.
 *   (a) ek query, binary tree: recursion - agar u aur v alag
 *       subtrees mein mile, to yeh node LCA hai.  O(n).
 *   (b) kai queries: BINARY LIFTING. up[j][x] = x ka 2^j-th ancestor.
 *       Gehre node ko same depth tak uthao, phir dono ko sabse badi
 *       jumps se uthao jo unhe alag rakhein.  O(n log n) preprocessing, har query O(log n).
 * Asli zindagi: org chart mein do employees ka sabse paas ka common boss; do file
 * paths ka common ancestor folder; do git branches ka merge base.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/tree_util.h"

/* (a) values distinct hain aur dono maujood */
const Node *lca_rec(const Node *t, int u, int v)
{
    if (!t || t->val == u || t->val == v) return t;
    const Node *l = lca_rec(t->left, u, v), *r = lca_rec(t->right, u, v);
    if (l && r) return t;                              /* har taraf ek */
    return l ? l : r;
}

/* (b) parent[] ki tarah diye tree par binary lifting (root ka parent = khud) */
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

static int naive_lca(const int *parent, int u, int v)  /* u ke ancestors mark karo, v se upar chalo */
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
        for (int x = 1; x < n; x++) parent[x] = rnd(0, 3) ? x - 1 : rnd(0, x - 1);   /* kuch gehre random trees */
        lift_build(parent, n);
        for (int q = 0; q < 2000; q++) { int u = rnd(0, n - 1), v = rnd(0, n - 1); assert(lift_lca(u, v) == naive_lca(parent, u, v)); }
    }
    printf("LCA (recursive and binary lifting) OK\n");
    return 0;
}
