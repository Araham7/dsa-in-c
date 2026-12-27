/* Problem 13: Binary tree ko IN PLACE ek "linked list" mein flatten karo jo
 *             pre-order follow kare, right pointers use karke (saare left pointers NULL).
 *       1                1 - 2 - 3 - 4 - 5 - 6   (->right ke saath)
 *      / \
 *     2   5
 *    / \   \
 *   3   4   6
 * O(1) extra memory (Morris jaisa): left child wale har node ke liye,
 * left subtree ka sabse right node dhoondho, right subtree wahan latkao,
 * left subtree ko right par le jao, left saaf karo, right ki taraf aage badho.
 */
#include <stdio.h>
#include <assert.h>
#include "tree_util.h"

void flatten(Node *t)
{
    for (Node *cur = t; cur; cur = cur->right) {
        if (!cur->left) continue;
        Node *pre = cur->left;
        while (pre->right) pre = pre->right;           /* pre-order mein left subtree ka aakhri node */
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
        for (Node *p = r, *nx; p; p = nx) { nx = p->right; free(p); }   /* ab yeh ek list hai */
    }
    printf("p13 OK\n");
    return 0;
}
