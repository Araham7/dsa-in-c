/* Example 05: Binary SEARCH tree: search, insert, delete, min/max.
 *
 * BST rule: for EVERY node, all keys in its left subtree < node < all keys in its right subtree.
 * So a search goes left or right at each step, like binary search - O(height).
 * Real life: the "higher / lower" number guessing game - every answer throws away
 * one side.
 *
 * DELETE has three cases:
 *   1. leaf            -> just remove it
 *   2. one child       -> the child takes its place
 *   3. two children    -> copy the in-order SUCCESSOR (smallest key in the right
 *                         subtree) into the node, then delete the successor
 *                         from the right subtree (it has no left child: case 1 or 2)
 * Checked against a sorted reference array after 50,000 random operations.
 */
#include <stdio.h>
#include <assert.h>
#include "../solutions/tree_util.h"

Node *bst_search(Node *t, int key)
{
    while (t && t->val != key) t = key < t->val ? t->left : t->right;    /* iterative: no recursion needed */
    return t;
}

Node *bst_insert(Node *t, int key)                     /* ignores duplicates */
{
    if (!t) return new_node(key);
    if (key < t->val) t->left = bst_insert(t->left, key);
    else if (key > t->val) t->right = bst_insert(t->right, key);
    return t;
}

Node *bst_min(Node *t) { while (t && t->left) t = t->left; return t; }
Node *bst_max(Node *t) { while (t && t->right) t = t->right; return t; }

Node *bst_delete(Node *t, int key)
{
    if (!t) return NULL;
    if (key < t->val) t->left = bst_delete(t->left, key);
    else if (key > t->val) t->right = bst_delete(t->right, key);
    else {
        if (!t->left)  { Node *r = t->right; free(t); return r; }   /* cases 1 and 2 */
        if (!t->right) { Node *l = t->left;  free(t); return l; }
        Node *s = bst_min(t->right);                               /* case 3: successor */
        t->val = s->val;
        t->right = bst_delete(t->right, s->val);
    }
    return t;
}

int main(void)
{
    Node *t = NULL;
    int keys[] = {50, 30, 70, 20, 40, 60, 80};
    for (int i = 0; i < 7; i++) t = bst_insert(t, keys[i]);
    tree_print(t);
    assert(bst_search(t, 60) && !bst_search(t, 65) && bst_min(t)->val == 20 && bst_max(t)->val == 80);
    t = bst_delete(t, 20);    /* leaf */
    t = bst_delete(t, 30);    /* one child (40) */
    t = bst_delete(t, 50);    /* two children: root becomes 60 */
    printf("after deleting 20, 30, 50:\n");
    tree_print(t);
    assert(t->val == 60);
    tree_free(t);

    static char present[1000];
    t = NULL;
    int out[1000];
    for (int it = 0; it < 50000; it++) {
        int k = rnd(0, 999);
        if (rnd(0, 1)) { t = bst_insert(t, k); present[k] = 1; }
        else { t = bst_delete(t, k); present[k] = 0; }
        if (it % 1000 == 0) {                          /* in-order must be exactly the present keys, sorted */
            int n = tree_inorder(t, out), j = 0;
            for (int v = 0; v < 1000; v++) if (present[v]) assert(out[j++] == v);
            assert(j == n);
        }
        assert((bst_search(t, k) != NULL) == present[k]);
    }
    int n = tree_size(t), lg = 0;
    while ((1 << (lg + 1)) <= n) lg++;
    printf("random BST: size %d, height %d (perfectly balanced would be %d)\n", n, tree_height(t), lg + 1);
    tree_free(t);
    return 0;
}
