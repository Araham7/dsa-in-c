/* Problem 13: Flatten a binary tree IN PLACE into a "linked list" that follows
 *             pre-order, using the right pointers (all left pointers NULL).
 *       1                1 - 2 - 3 - 4 - 5 - 6   (along ->right)
 *      / \
 *     2   5
 *    / \   \
 *   3   4   6
 * O(1) extra memory (Morris-like): for each node with a left child, find the
 * rightmost node of the left subtree, hang the right subtree there, move the
 * left subtree to the right, clear left, continue to the right.
 */
#include <stdio.h>
#include <assert.h>
#include "tree_util.h"

void flatten(Node *t)
{
    for (Node *cur = t; cur; cur = cur->right) {
        if (!cur->left) continue;
        Node *pre = cur->left;
        while (pre->right) pre = pre->right;           /* last node of the left subtree in pre-order */
        pre->right = cur->right;
        cur->right = cur->left;
        cur->left = NULL;
    }
}

static int pre_rec(const Node *t, int *o) { if (!t) return 0; o[0] = t->val; int k = 1 + pre_rec(t->left, o + 1); return k + pre_rec(t->right, o + k); }

int main(void)
{
    int x[400];
    for (int it = 0; it < 500; it++) {
        int n = rnd(0, 300);
        Node *r = random_tree(n, 0, 999);
        pre_rec(r, x);
        flatten(r);
        int i = 0;
        for (Node *p = r; p; p = p->right) { assert(!p->left && p->val == x[i]); i++; }
        assert(i == n);
        for (Node *p = r, *nx; p; p = nx) { nx = p->right; free(p); }   /* it is a list now */
    }
    printf("p13 OK\n");
    return 0;
}
