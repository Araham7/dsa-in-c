/* সমস্যা 13: Binary tree-কে IN PLACE একটি "linked list"-এ flatten করো যা
 *             pre-order মানে, right pointer ব্যবহার করে (সব left pointer NULL)।
 *       1                1 - 2 - 3 - 4 - 5 - 6   (->right ধরে)
 *      / \
 *     2   5
 *    / \   \
 *   3   4   6
 * O(1) বাড়তি মেমরি (Morris-এর মতো): left child থাকা প্রতিটি node-এ
 * left subtree-র সবচেয়ে ডানের node খোঁজো, right subtree সেখানে ঝোলাও,
 * left subtree right-এ সরাও, left পরিষ্কার করো, ডানে এগোও।
 */
#include <stdio.h>
#include <assert.h>
#include "tree_util.h"

void flatten(Node *t)
{
    for (Node *cur = t; cur; cur = cur->right) {
        if (!cur->left) continue;
        Node *pre = cur->left;
        while (pre->right) pre = pre->right;           /* pre-order-এ left subtree-র শেষ node */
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
        for (Node *p = r, *nx; p; p = nx) { nx = p->right; free(p); }   /* এখন এটি একটি list */
    }
    printf("p13 OK\n");
    return 0;
}
