/* Problem 20: BST ko aise trim karo ki sirf [lo, hi] ki keys bachein (aur baaki free karo).
 *   Agar t->val < lo, t aur uska poora LEFT subtree bahut chhote hain: unhe free karo aur
 *   trimmed right subtree ke saath aage badho. > hi ke liye symmetric. Warna dono
 *   children trim karo. BST kram ki wajah se dhoondhne ki zaroorat nahi.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "tree_util.h"

Node *trim(Node *t, int lo, int hi)
{
    if (!t) return NULL;
    if (t->val < lo) { Node *r = t->right; tree_free(t->left); free(t); return trim(r, lo, hi); }
    if (t->val > hi) { Node *l = t->left; tree_free(t->right); free(t); return trim(l, lo, hi); }
    t->left = trim(t->left, lo, hi);
    t->right = trim(t->right, lo, hi);
    return t;
}

static int is_bst(const Node *t, long long lo, long long hi) { return !t || (t->val > lo && t->val < hi && is_bst(t->left, lo, t->val) && is_bst(t->right, t->val, hi)); }

int main(void)
{
    int x[600], y[600];
    for (int it = 0; it < 500; it++) {
        int n = rnd(0, 400);
        Node *r = random_bst(n, 0, 999);
        int k = tree_inorder(r, x), lo = rnd(0, 999), hi = lo + rnd(0, 400);
        r = trim(r, lo, hi);
        int m = tree_inorder(r, y), j = 0;
        for (int i = 0; i < k; i++) if (x[i] >= lo && x[i] <= hi) assert(y[j++] == x[i]);
        assert(j == m && is_bst(r, -1, 100000));
        tree_free(r);
    }
    printf("p20 OK\n");
    return 0;
}
