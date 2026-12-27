/* Example 06: Sawaal jinka jawab BST deta hai par hash table nahi (KRAM queries).
 *   - kya yeh tree valid BST hai?        (low, high) bounds tree mein neeche bhejo
 *   - k-th smallest                    in-order walk, k-th par ruko
 *   - floor(x) / ceil(x)               sabse badi key <= x / sabse chhoti key >= x
 *   - range [lo, hi]                   aise poore subtrees chhodo jinmein range ki keys nahi ho sakti
 *   - key ka successor               agli badi key
 * Har ek sorted array se jaancha gaya.
 * Validate karte waqt aam galti: sirf node vs uske CHILDREN check karna.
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

int is_bst(const Node *t, long long lo, long long hi)  /* har key (lo, hi) mein honi chahiye */
{
    if (!t) return 1;
    if (t->val <= lo || t->val >= hi) return 0;
    return is_bst(t->left, lo, t->val) && is_bst(t->right, t->val, hi);
}

static int kth_rec(const Node *t, int *k)              /* value ya NIL return karta hai; k ghatata hai */
{
    if (!t) return NIL;
    int v = kth_rec(t->left, k);
    if (v != NIL) return v;
    if (--*k == 0) return t->val;
    return kth_rec(t->right, k);
}
int kth_smallest(const Node *t, int k) { return kth_rec(t, &k); }

int bst_floor(const Node *t, int x)                    /* na ho to NIL */
{
    int best = NIL;
    while (t) {
        if (t->val == x) return x;
        if (t->val < x) { best = t->val; t = t->right; }   /* candidate; shaayad right par koi bada ho */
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

int range(const Node *t, int lo, int hi, int *out)     /* [lo, hi] mein keys, sorted */
{
    if (!t) return 0;
    int k = 0;
    if (t->val > lo) k += range(t->left, lo, hi, out);  /* left side tabhi madad kar sakta hai jab t > lo */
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
