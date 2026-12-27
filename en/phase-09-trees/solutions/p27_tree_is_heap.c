/* Problem 27: Is a pointer-based binary tree a valid MAX-HEAP?
 *   It must be (1) COMPLETE and (2) every parent >= its children.
 * Completeness by index: number nodes like an array heap (root 0, children
 * 2i+1, 2i+2). The tree is complete iff every index is < n (the node count).
 * Also: is an ARRAY a max-heap (just check a[(i-1)/2] >= a[i]).
 */
#include <stdio.h>
#include <assert.h>
#include "tree_util.h"

static int complete(const Node *t, long long idx, int n)
{
    if (!t) return 1;
    if (idx >= n) return 0;                            /* a gap appeared before this node */
    return complete(t->left, 2 * idx + 1, n) && complete(t->right, 2 * idx + 2, n);
}
static int heap_order(const Node *t)
{
    if (!t) return 1;
    if (t->left && t->left->val > t->val) return 0;
    if (t->right && t->right->val > t->val) return 0;
    return heap_order(t->left) && heap_order(t->right);
}
int is_max_heap(const Node *t) { return complete(t, 0, tree_size(t)) && heap_order(t); }

int array_is_max_heap(const int *a, int n) { for (int i = 1; i < n; i++) if (a[(i - 1) / 2] < a[i]) return 0; return 1; }

int main(void)
{
    int a[] = {10, 9, 8, 7, 6, 5, 4}, b[] = {10, 9, 8, 7, NIL, 5}, c[] = {10, 11, 8};
    Node *t = tree_from_level(a, 7), *u = tree_from_level(b, 6), *v = tree_from_level(c, 3);
    assert(is_max_heap(t) && !is_max_heap(u) && !is_max_heap(v));
    tree_free(t); tree_free(u); tree_free(v);
    int x[200];
    for (int it = 0; it < 3000; it++) {               /* array -> tree (complete by construction) must agree */
        int n = rnd(0, 60);
        for (int i = 0; i < n; i++) x[i] = rnd(0, 5);
        if (rnd(0, 1)) for (int i = 1; i < n; i++) if (x[i] > x[(i - 1) / 2]) x[i] = x[(i - 1) / 2];   /* often a real heap */
        t = tree_from_level(x, n);
        assert(is_max_heap(t) == array_is_max_heap(x, n));
        tree_free(t);
        if (n > 2) {                                   /* punch a hole: no longer complete */
            int y[200];
            for (int i = 0; i < n; i++) y[i] = x[i];
            y[rnd(1, n - 2)] = NIL;
            t = tree_from_level(y, n);
            assert(!is_max_heap(t));
            tree_free(t);
        }
    }
    printf("p27 OK\n");
    return 0;
}
