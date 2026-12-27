/* Problem 19: BST ITERATOR: next() agli sabse chhoti key return karta hai, has_next() batata hai
 *             ki koi hai ya nahi. Har call O(1) amortised, O(height) memory.
 * Abhi visit karne wali "left spine" ka stack rakho: init root aur uske saare
 * left descendants push karta hai; next() ek node pop karta hai, phir uske right
 * child ki left spine push karta hai. Har node ek baar push aur pop -> O(1) amortised.
 * Bonus: do iterators (ascending aur descending) "BST mein two sum" ko
 * O(n) time aur O(h) memory mein hal karte hain.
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

int two_sum_bst(const Node *root, int k)              /* sum k wale do ALAG nodes? */
{
    Iter lo = iter_new(root, 0), hi = iter_new(root, 1);
    int ok = 0;
    if (has_next(&lo)) {
        int a = next(&lo), b = next(&hi);
        while (a < b) {                                /* sorted kram par classic two pointers */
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
