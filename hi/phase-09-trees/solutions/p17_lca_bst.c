/* प्रश्न 17: BST में lowest common ancestor - कोई recursion नहीं, कोई अतिरिक्त मेमोरी नहीं।
 * Root से चलें: अगर दोनों keys छोटी हैं left जाएँ, अगर दोनों बड़ी right जाएँ,
 * वरना (वे यहाँ बँटती हैं, या एक इस node के बराबर है) यह node LCA है।
 * O(height)। General binary-tree LCA (recursion) से जाँचा गया।
 */
#include <stdio.h>
#include <assert.h>
#include "tree_util.h"

const Node *lca_bst(const Node *t, int p, int q)
{
    while (t) {
        if (p < t->val && q < t->val) t = t->left;
        else if (p > t->val && q > t->val) t = t->right;
        else return t;
    }
    return NULL;
}

static const Node *lca_general(const Node *t, int p, int q)
{
    if (!t || t->val == p || t->val == q) return t;
    const Node *l = lca_general(t->left, p, q), *r = lca_general(t->right, p, q);
    return l && r ? t : l ? l : r;
}

int main(void)
{
    int a[] = {6, 2, 8, 0, 4, 7, 9, NIL, NIL, 3, 5};
    Node *t = tree_from_level(a, 11);
    assert(lca_bst(t, 2, 8)->val == 6 && lca_bst(t, 2, 4)->val == 2 && lca_bst(t, 3, 5)->val == 4);
    tree_free(t);
    int keys[300];
    for (int it = 0; it < 300; it++) {
        int n = rnd(1, 300);
        Node *r = random_bst(n, 0, 999);
        tree_inorder(r, keys);
        for (int q = 0; q < 50; q++) {
            int x = keys[rnd(0, n - 1)], y = keys[rnd(0, n - 1)];
            assert(lca_bst(r, x, y) == lca_general(r, x, y));
        }
        tree_free(r);
    }
    printf("p17 OK\n");
    return 0;
}
