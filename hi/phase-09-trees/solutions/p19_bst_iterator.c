/* प्रश्न 19: BST ITERATOR: next() अगली सबसे छोटी key लौटाता है, has_next() बताता है
 *             कि कोई है या नहीं। हर call O(1) amortised, O(height) मेमोरी।
 * अभी visit करने वाली "left spine" का stack रखें: init root और उसके सभी
 * left descendants push करता है; next() एक node pop करता है, फिर उसके right
 * child की left spine push करता है। हर node एक बार push और pop -> O(1) amortised।
 * Bonus: दो iterators (ascending और descending) "BST में two sum" को
 * O(n) समय और O(h) मेमोरी में हल करते हैं।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "tree_util.h"

typedef struct { const Node **st; int top; int desc; } Iter;

static void push_spine(Iter *it, const Node *t) { while (t) { it->st[it->top++] = t; t = it->desc ? t->right : t->left; } }
Iter iter_new(const Node *root, int descending)
{
    Iter it = {malloc((tree_height(root) + 1) * sizeof(Node *)), 0, descending};
    push_spine(&it, root);
    return it;
}
int has_next(const Iter *it) { return it->top > 0; }
int next(Iter *it)
{
    const Node *t = it->st[--it->top];
    push_spine(it, it->desc ? t->left : t->right);
    return t->val;
}

int two_sum_bst(const Node *root, int k)              /* योग k वाले दो अलग nodes? */
{
    Iter lo = iter_new(root, 0), hi = iter_new(root, 1);
    int ok = 0;
    if (has_next(&lo)) {
        int a = next(&lo), b = next(&hi);
        while (a < b) {                                /* sorted क्रम पर प्रसिद्ध two pointers */
            if (a + b == k) { ok = 1; break; }
            if (a + b < k) { if (!has_next(&lo)) break; a = next(&lo); }
            else { if (!has_next(&hi)) break; b = next(&hi); }
        }
    }
    free(lo.st); free(hi.st);
    return ok;
}

int main(void)
{
    int x[600];
    for (int it = 0; it < 300; it++) {
        int n = rnd(0, 500);
        Node *r = random_bst(n, 0, 2000);
        int k = tree_inorder(r, x), i = 0;
        Iter a = iter_new(r, 0);
        while (has_next(&a)) assert(next(&a) == x[i++]);
        assert(i == k);
        free(a.st);
        for (int q = 0; q < 20; q++) {
            int target = rnd(0, 4000), want = 0;
            for (int p = 0; p < k && !want; p++) for (int s = p + 1; s < k; s++) if (x[p] + x[s] == target) { want = 1; break; }
            assert(two_sum_bst(r, target) == want);
        }
        tree_free(r);
    }
    printf("p19 OK\n");
    return 0;
}
