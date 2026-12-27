/* সমস্যা 21: BST-এর দুটি node ভুল করে SWAP হয়েছে। Structure না বদলে
 *             এটি ঠিক করো।
 * BST-এর in-order sorted; দুটি মান swap করলে হয়
 *   একটি "পতন"  (পাশাপাশি swap):   1 3 2 4      -> 3 আর 2 swap করো
 *   দুটি "পতন" (দূরে দূরে):       1 5 3 4 2 6  -> first = 5 (প্রথম পতনের বড়),
 *                                                  second = 2 (দ্বিতীয় পতনের ছোট)
 * এটি MORRIS in-order দিয়ে করো -> O(1) বাড়তি মেমরি।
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
        if (prev && prev->val > visit->val) {          /* একটি পতন */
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
        int tmp = nd[i]->val; nd[i]->val = nd[j]->val; nd[j]->val = tmp;   /* ভাঙো */
        recover(r);
        tree_inorder(r, y);
        for (int q = 0; q < n; q++) assert(x[q] == y[q]);
        tree_free(r);
    }
    printf("p21 OK\n");
    return 0;
}
