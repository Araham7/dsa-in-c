/* उदाहरण 04: Pre-order + in-order sequences से tree दोबारा बनाएँ (distinct मान)।
 *
 *   pre = 3 9 20 15 7      पहला pre-order मान root है (3)
 *   in  = 9 3 15 20 7      in-order में, 3 के बाएँ का सब left subtree है (9),
 *                          3 के दाएँ का सब right subtree है (15 20 7)
 *   दोनों हिस्सों पर recurse करें।  O(n) के लिए hash/direct table मान -> 'in' में index इस्तेमाल करें।
 * दोनों क्यों? अकेला pre-order (या अकेला in-order) आकार तय नहीं करता:
 * कई trees एक pre-order साझा करते हैं। (Pre + post भी ambiguous है जब node का एक child हो।)
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/tree_util.h"

static int *where;                                     /* where[v] = in-order ऐरे में v का index */
static const int *PRE;
static int pre_i;

static Node *build(int lo, int hi)                     /* in[lo..hi] से बना subtree */
{
    if (lo > hi) return NULL;
    Node *t = new_node(PRE[pre_i++]);
    int m = where[t->val];
    t->left = build(lo, m - 1);                        /* pre-order: आगे left subtree आता है */
    t->right = build(m + 1, hi);
    return t;
}

Node *from_pre_in(const int *pre, const int *in, int n, int maxval)
{
    where = malloc((maxval + 1) * sizeof(int));
    for (int i = 0; i < n; i++) where[in[i]] = i;
    PRE = pre; pre_i = 0;
    Node *t = build(0, n - 1);
    free(where);
    return t;
}

static int pre_rec(const Node *t, int *o) { if (!t) return 0; o[0] = t->val; int k = 1 + pre_rec(t->left, o + 1); return k + pre_rec(t->right, o + k); }

int main(void)
{
    int pre[] = {3, 9, 20, 15, 7}, in[] = {9, 3, 15, 20, 7}, lvl[] = {3, 9, 20, NIL, NIL, 15, 7};
    Node *t = from_pre_in(pre, in, 5, 20), *want = tree_from_level(lvl, 7);
    assert(tree_equal(t, want));
    tree_print(t);
    tree_free(t); tree_free(want);

    int p[400], q[400];
    for (int it = 0; it < 300; it++) {
        int n = rnd(0, 300);
        Node *r = random_bst(n, 0, 999);               /* distinct मान; हम आकार दोबारा बनाते हैं */
        pre_rec(r, p);
        tree_inorder(r, q);
        Node *b = from_pre_in(p, q, n, 999);
        assert(tree_equal(r, b));
        tree_free(r); tree_free(b);
    }
    printf("rebuild from pre-order + in-order OK\n");
    return 0;
}
