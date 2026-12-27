/* Problem 06: Right side view - the value you see at each level looking from the right
 *             (the LAST node of every level). Also the left view.
 *      1
 *    /   \        right view: 1 3 4      left view: 1 2 5
 *   2     3
 *    \     \
 *     5     4
 * DFS trick: visit RIGHT before LEFT; the first node seen at a new depth is the
 * rightmost of that depth.  Checked against BFS (last of each level).
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "tree_util.h"

static void dfs(const Node *t, int d, int *out, int *count, int right_first)
{
    if (!t) return;
    if (d == *count) out[(*count)++] = t->val;          /* first visit to this depth */
    dfs(right_first ? t->right : t->left, d + 1, out, count, right_first);
    dfs(right_first ? t->left : t->right, d + 1, out, count, right_first);
}
int right_view(const Node *t, int *out) { int c = 0; dfs(t, 0, out, &c, 1); return c; }
int left_view(const Node *t, int *out) { int c = 0; dfs(t, 0, out, &c, 0); return c; }

static int bfs_view(const Node *t, int *out, int last)
{
    if (!t) return 0;
    int n = tree_size(t), h = 0, tl = 0, c = 0;
    const Node **q = malloc(n * sizeof *q);
    q[tl++] = t;
    while (h < tl) {
        int w = tl - h;
        for (int i = 0; i < w; i++) {
            const Node *p = q[h++];
            if ((last && i == w - 1) || (!last && i == 0)) out[c++] = p->val;
            if (p->left) q[tl++] = p->left;
            if (p->right) q[tl++] = p->right;
        }
    }
    free(q);
    return c;
}

int main(void)
{
    int a[] = {1, 2, 3, NIL, 5, NIL, 4}, o[8];
    Node *t = tree_from_level(a, 7);
    assert(right_view(t, o) == 3 && o[0] == 1 && o[1] == 3 && o[2] == 4);
    assert(left_view(t, o) == 3 && o[2] == 5);
    tree_free(t);
    int x[400], y[400];
    for (int it = 0; it < 500; it++) {
        Node *r = random_tree(rnd(0, 300), 0, 999);
        int k = right_view(r, x);
        assert(bfs_view(r, y, 1) == k);
        for (int i = 0; i < k; i++) assert(x[i] == y[i]);
        k = left_view(r, x);
        assert(bfs_view(r, y, 0) == k);
        for (int i = 0; i < k; i++) assert(x[i] == y[i]);
        tree_free(r);
    }
    printf("p06 OK\n");
    return 0;
}
