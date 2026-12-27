/* Problem 11: IN-order + POST-order se tree banao (distinct values).
 *   in = 9 3 15 20 7, post = 9 15 7 20 3  ->  3 (9) (20 (15) (7))
 * AAKHRI post-order value root hai. Post-order ko ULTA chalne se
 * root, right subtree, left subtree milte hain - isliye pehle RIGHT child banao.
 * Table ke through index lookup ise O(n) banata hai.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "tree_util.h"

static int *where, post_i;
static const int *POST;

static Node *build(int lo, int hi)
{
    if (lo > hi) return NULL;
    Node *t = new_node(POST[post_i--]);
    int m = where[t->val];
    t->right = build(m + 1, hi);                       /* pehle right! */
    t->left = build(lo, m - 1);
    return t;
}

Node *from_in_post(const int *in, const int *post, int n, int maxv)
{
    where = malloc((maxv + 1) * sizeof(int));
    for (int i = 0; i < n; i++) where[in[i]] = i;
    POST = post; post_i = n - 1;
    Node *t = build(0, n - 1);
    free(where);
    return t;
}

static int post_rec(const Node *t, int *o) { if (!t) return 0; int k = post_rec(t->left, o); k += post_rec(t->right, o + k); o[k] = t->val; return k + 1; }

int main(void)
{
    int in[] = {9, 3, 15, 20, 7}, post[] = {9, 15, 7, 20, 3}, lv[] = {3, 9, 20, NIL, NIL, 15, 7};
    Node *t = from_in_post(in, post, 5, 20), *w = tree_from_level(lv, 7);
    assert(tree_equal(t, w));
    tree_free(t); tree_free(w);
    int x[400], y[400];
    for (int it = 0; it < 300; it++) {
        int n = rnd(0, 300);
        Node *r = random_bst(n, 0, 999);
        tree_inorder(r, x);
        post_rec(r, y);
        Node *b = from_in_post(x, y, n, 999);
        assert(tree_equal(r, b));
        tree_free(r); tree_free(b);
    }
    printf("p11 OK\n");
    return 0;
}
