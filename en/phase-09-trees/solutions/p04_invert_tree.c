/* Problem 04: Invert (mirror) a binary tree in place - recursively and with a queue.
 *      4              4
 *    /   \          /   \
 *   2     7   ->   7     2
 *  / \   / \      / \   / \
 * 1   3 6   9    9   6 3   1
 * Check: in-order of the inverted tree = REVERSED in-order of the original;
 *        inverting twice gives the original back.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "tree_util.h"

Node *invert(Node *t)
{
    if (!t) return NULL;
    Node *l = invert(t->left), *r = invert(t->right);
    t->left = r; t->right = l;
    return t;
}

Node *invert_iter(Node *t)
{
    if (!t) return NULL;
    int n = tree_size(t), head = 0, tail = 0;
    Node **q = malloc(n * sizeof *q);
    q[tail++] = t;
    while (head < tail) {
        Node *p = q[head++], *tmp = p->left;
        p->left = p->right; p->right = tmp;            /* swap, then visit children */
        if (p->left) q[tail++] = p->left;
        if (p->right) q[tail++] = p->right;
    }
    free(q);
    return t;
}

int main(void)
{
    int a[] = {4, 2, 7, 1, 3, 6, 9}, b[] = {4, 7, 2, 9, 6, 3, 1};
    Node *t = tree_from_level(a, 7), *want = tree_from_level(b, 7);
    assert(tree_equal(invert(t), want));
    tree_free(t); tree_free(want);
    int x[400], y[400];
    for (int it = 0; it < 500; it++) {
        int n = rnd(0, 300);
        Node *r = random_tree(n, 0, 99);
        tree_inorder(r, x);
        invert(r);
        tree_inorder(r, y);
        for (int i = 0; i < n; i++) assert(y[i] == x[n - 1 - i]);
        invert_iter(r);
        tree_inorder(r, y);
        for (int i = 0; i < n; i++) assert(y[i] == x[i]);
        tree_free(r);
    }
    printf("p04 OK\n");
    return 0;
}
