/* उदाहरण 06: प्रश्न जिनका उत्तर BST देता है पर hash table नहीं (क्रम queries)।
 *   - क्या यह tree valid BST है?        (low, high) bounds tree में नीचे भेजें
 *   - k-वाँ सबसे छोटा                    in-order walk, k-वें पर रुकें
 *   - floor(x) / ceil(x)               सबसे बड़ी key <= x / सबसे छोटी key >= x
 *   - range [lo, hi]                   ऐसे पूरे subtrees छोड़ें जिनमें range की keys नहीं हो सकतीं
 *   - key का successor               अगली बड़ी key
 * हर एक sorted ऐरे से जाँचा गया।
 * Validate करते समय आम ग़लती: सिर्फ़ node बनाम उसके CHILDREN जाँचना।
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

int is_bst(const Node *t, long long lo, long long hi)  /* हर key (lo, hi) में होनी चाहिए */
{
    if (!t) return 1;
    if (t->val <= lo || t->val >= hi) return 0;
    return is_bst(t->left, lo, t->val) && is_bst(t->right, t->val, hi);
}

static int kth_rec(const Node *t, int *k)              /* मान या NIL लौटाता है; k घटाता है */
{
    if (!t) return NIL;
    int v = kth_rec(t->left, k);
    if (v != NIL) return v;
    if (--*k == 0) return t->val;
    return kth_rec(t->right, k);
}
int kth_smallest(const Node *t, int k) { return kth_rec(t, &k); }

int bst_floor(const Node *t, int x)                    /* न हो तो NIL */
{
    int best = NIL;
    while (t) {
        if (t->val == x) return x;
        if (t->val < x) { best = t->val; t = t->right; }   /* उम्मीदवार; शायद दाईं ओर कोई बड़ा हो */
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

int range(const Node *t, int lo, int hi, int *out)     /* [lo, hi] में keys, sorted */
{
    if (!t) return 0;
    int k = 0;
    if (t->val > lo) k += range(t->left, lo, hi, out);  /* left side तभी मदद कर सकता है जब t > lo */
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
