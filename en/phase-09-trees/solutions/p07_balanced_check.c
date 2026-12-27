/* Problem 07: Is the tree height-balanced (at EVERY node, the two subtree heights
 *             differ by at most 1)?
 * Naive: at every node call height() twice -> O(n^2) on a chain.
 * O(n): one post-order pass that returns the height, or -1 meaning "already
 *       unbalanced below" (the -1 bubbles up immediately).
 */
#include <stdio.h>
#include <assert.h>
#include "tree_util.h"

static int check(const Node *t)                        /* height, or -1 if unbalanced */
{
    if (!t) return 0;
    int l = check(t->left);
    if (l < 0) return -1;
    int r = check(t->right);
    if (r < 0 || l - r > 1 || r - l > 1) return -1;
    return 1 + (l > r ? l : r);
}
int balanced(const Node *t) { return check(t) >= 0; }

static int naive(const Node *t)
{
    if (!t) return 1;
    int d = tree_height(t->left) - tree_height(t->right);
    return d >= -1 && d <= 1 && naive(t->left) && naive(t->right);
}

int main(void)
{
    int a[] = {3, 9, 20, NIL, NIL, 15, 7}, b[] = {1, 2, 2, 3, 3, NIL, NIL, 4, 4};
    Node *t = tree_from_level(a, 7), *u = tree_from_level(b, 9);
    assert(balanced(t) && !balanced(u));
    tree_free(t); tree_free(u);
    for (int it = 0; it < 3000; it++) {
        Node *r = random_tree(rnd(0, 20), 0, 9);
        assert(balanced(r) == naive(r));
        tree_free(r);
    }
    printf("p07 OK\n");
    return 0;
}
