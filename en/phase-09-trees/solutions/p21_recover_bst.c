/* Problem 21: Two nodes of a BST were SWAPPED by mistake. Fix it without changing
 *             the structure.
 * In-order of a BST is sorted; swapping two values creates either
 *   one "drop"  (adjacent swap):   1 3 2 4      -> swap 3 and 2
 *   two "drops" (far apart):       1 5 3 4 2 6  -> first = 5 (first drop's bigger),
 *                                                  second = 2 (second drop's smaller)
 * Do it with MORRIS in-order -> O(1) extra memory.
 */
#include <stdio.h>
#include <assert.h>
#include "tree_util.h"

void recover(Node *t)
{
    Node *first = NULL, *second = NULL, *prev = NULL, *cur = t;
    while (cur) {
        Node *visit = NULL;
        if (!cur->left) { visit = cur; }
        else {
            Node *pre = cur->left;
            while (pre->right && pre->right != cur) pre = pre->right;
            if (!pre->right) { pre->right = cur; cur = cur->left; continue; }
            pre->right = NULL;
            visit = cur;
        }
        if (prev && prev->val > visit->val) {          /* a drop */
            if (!first) first = prev;
            second = visit;
        }
        prev = visit;
        cur = cur->right;
    }
    if (first) { int tmp = first->val; first->val = second->val; second->val = tmp; }
}

static void nodes_inorder(Node *t, Node **out, int *k) { if (!t) return; nodes_inorder(t->left, out, k); out[(*k)++] = t; nodes_inorder(t->right, out, k); }

int main(void)
{
    int x[600], y[600];
    Node *nd[600];
    for (int it = 0; it < 500; it++) {
        int n = rnd(2, 400), k = 0;
        Node *r = random_bst(n, 0, 2000);
        tree_inorder(r, x);
        nodes_inorder(r, nd, &k);
        int i = rnd(0, n - 1), j = rnd(0, n - 1);
        while (j == i) j = rnd(0, n - 1);
        int tmp = nd[i]->val; nd[i]->val = nd[j]->val; nd[j]->val = tmp;   /* break it */
        recover(r);
        tree_inorder(r, y);
        for (int q = 0; q < n; q++) assert(x[q] == y[q]);
        tree_free(r);
    }
    printf("p21 OK\n");
    return 0;
}
