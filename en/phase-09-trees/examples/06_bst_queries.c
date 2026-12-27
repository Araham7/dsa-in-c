/* Example 06: Questions a BST answers that a hash table cannot (ORDER queries).
 *   - is this tree a valid BST?        pass (low, high) bounds down the tree
 *   - k-th smallest                    in-order walk, stop at the k-th
 *   - floor(x) / ceil(x)               largest key <= x / smallest key >= x
 *   - range [lo, hi]                   skip whole subtrees that can't contain keys in range
 *   - successor of a key               next bigger key
 * Each checked against a sorted array.
 * Common mistake when validating: checking only node vs its CHILDREN.
 *        10
 *       /  \        5 < 15 and 6 < 15 locally fine, but 6 is in the RIGHT
 *      5    15      subtree of 10 and 6 < 10  ->  NOT a BST.
 *          /  \
 *         6    20
 */
#include <stdio.h>
#include <limits.h>
#include <assert.h>
#include "../solutions/tree_util.h"

int is_bst(const Node *t, long long lo, long long hi)  /* every key must be in (lo, hi) */
{
    if (!t) return 1;
    if (t->val <= lo || t->val >= hi) return 0;
    return is_bst(t->left, lo, t->val) && is_bst(t->right, t->val, hi);
}

static int kth_rec(const Node *t, int *k)              /* returns the value or NIL; decrements k */
{
    if (!t) return NIL;
    int v = kth_rec(t->left, k);
    if (v != NIL) return v;
    if (--*k == 0) return t->val;
    return kth_rec(t->right, k);
}
int kth_smallest(const Node *t, int k) { return kth_rec(t, &k); }

int bst_floor(const Node *t, int x)                    /* NIL if none */
{
    int best = NIL;
    while (t) {
        if (t->val == x) return x;
        if (t->val < x) { best = t->val; t = t->right; }   /* candidate; maybe a bigger one on the right */
        else t = t->left;
    }
    return best;
}
int bst_ceil(const Node *t, int x)
{
    int best = NIL;
    while (t) {
        if (t->val == x) return x;
        if (t->val > x) { best = t->val; t = t->left; }
        else t = t->right;
    }
    return best;
}

int range(const Node *t, int lo, int hi, int *out)     /* keys in [lo, hi], sorted */
{
    if (!t) return 0;
    int k = 0;
    if (t->val > lo) k += range(t->left, lo, hi, out);  /* left side can only help if t > lo */
    if (t->val >= lo && t->val <= hi) out[k++] = t->val;
    if (t->val < hi) k += range(t->right, lo, hi, out + k);
    return k;
}

int main(void)
{
    int bad[] = {10, 5, 15, NIL, NIL, 6, 20};
    Node *b = tree_from_level(bad, 7);
    assert(!is_bst(b, LLONG_MIN, LLONG_MAX));
    tree_free(b);

    int sorted[600], got[600];
    for (int it = 0; it < 300; it++) {
        int n = rnd(1, 500);
        Node *t = random_bst(n, 0, 2000);
        assert(is_bst(t, LLONG_MIN, LLONG_MAX));
        tree_inorder(t, sorted);
        for (int k = 1; k <= n; k += 1 + n / 20) assert(kth_smallest(t, k) == sorted[k - 1]);
        for (int q = 0; q < 50; q++) {
            int x = rnd(-5, 2005), f = NIL, c = NIL;
            for (int i = 0; i < n; i++) { if (sorted[i] <= x) f = sorted[i]; if (sorted[i] >= x && c == NIL) c = sorted[i]; }
            assert(bst_floor(t, x) == f && bst_ceil(t, x) == c);
            int lo = rnd(0, 2000), hi = lo + rnd(0, 300), m = range(t, lo, hi, got), j = 0;
            for (int i = 0; i < n; i++) if (sorted[i] >= lo && sorted[i] <= hi) assert(got[j++] == sorted[i]);
            assert(j == m);
        }
        tree_free(t);
    }
    printf("BST order queries OK\n");
    return 0;
}
