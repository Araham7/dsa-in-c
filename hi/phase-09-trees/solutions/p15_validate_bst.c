/* प्रश्न 15: BST validate करें (strict: कोई duplicates नहीं), तीन तरीकों से:
 *   (a) long long की तरह नीचे भेजे bounds (ताकि INT_MIN / INT_MAX keys चलें)
 *   (b) in-order STRICTLY बढ़ता होना चाहिए - पिछला मान याद रखें
 *   (c) stack के साथ iterative in-order (कोई recursion नहीं)
 * तीनों random trees पर सहमत होने चाहिए (कुछ valid BSTs, कुछ टूटे)।
 */
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <assert.h>
#include "tree_util.h"

static int by_bounds(const Node *t, long long lo, long long hi)
{
    if (!t) return 1;
    if (t->val <= lo || t->val >= hi) return 0;
    return by_bounds(t->left, lo, t->val) && by_bounds(t->right, t->val, hi);
}
int valid_a(const Node *t) { return by_bounds(t, LLONG_MIN, LLONG_MAX); }

static int inorder_ok(const Node *t, long long *prev)
{
    if (!t) return 1;
    if (!inorder_ok(t->left, prev)) return 0;
    if (t->val <= *prev) return 0;
    *prev = t->val;
    return inorder_ok(t->right, prev);
}
int valid_b(const Node *t) { long long prev = LLONG_MIN; return inorder_ok(t, &prev); }

int valid_c(const Node *t)
{
    int n = tree_size(t), top = 0, ok = 1;
    const Node **st = malloc((n + 1) * sizeof *st);
    long long prev = LLONG_MIN;
    const Node *cur = t;
    while ((cur || top) && ok) {
        while (cur) { st[top++] = cur; cur = cur->left; }
        cur = st[--top];
        if (cur->val <= prev) ok = 0;
        prev = cur->val;
        cur = cur->right;
    }
    free(st);
    return ok;
}

int main(void)
{
    int a[] = {2, 1, 3}, b[] = {5, 1, 4, NIL, NIL, 3, 6}, c[] = {INT_MIN, NIL, INT_MAX}, d[] = {1, 1};
    Node *t[4] = {tree_from_level(a, 3), tree_from_level(b, 7), tree_from_level(c, 3), tree_from_level(d, 2)};
    int want[4] = {1, 0, 1, 0};
    for (int i = 0; i < 4; i++) { assert(valid_a(t[i]) == want[i] && valid_b(t[i]) == want[i] && valid_c(t[i]) == want[i]); tree_free(t[i]); }
    for (int it = 0; it < 1000; it++) {
        Node *r = rnd(0, 1) ? random_bst(rnd(0, 100), 0, 300) : random_tree(rnd(0, 8), 0, 20);
        if (r && rnd(0, 2) == 0) r->val += rnd(-3, 3);  /* कभी-कभी इसे थोड़ा तोड़ें */
        int x = valid_a(r);
        assert(x == valid_b(r) && x == valid_c(r));
        tree_free(r);
    }
    printf("p15 OK\n");
    return 0;
}
