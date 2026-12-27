/* উদাহরণ 05: Binary SEARCH tree: search, insert, delete, min/max।
 *
 * BST নিয়ম: প্রতিটি node-এর জন্য, left subtree-র সব key < node < right subtree-র সব key।
 * তাই search প্রতিটি ধাপে left বা right-এ যায়, binary search-এর মতো - O(height)।
 * বাস্তব জীবন: "বেশি / কম" সংখ্যা-অনুমান খেলা - প্রতিটি উত্তর এক দিক
 * বাদ দেয়।
 *
 * DELETE-এর তিনটি ক্ষেত্র:
 *   1. leaf            -> শুধু সরাও
 *   2. একটি child        -> child তার জায়গা নেয়
 *   3. দুটি child     -> in-order SUCCESSOR (right subtree-র ক্ষুদ্রতম key)-কে
 *                         node-এ copy করো, তারপর successor-কে right subtree থেকে
 *                         delete করো (তার left child নেই: case 1 বা 2)
 * 50,000টি random অপারেশনের পর sorted reference অ্যারে দিয়ে যাচাই।
 */
#include <stdio.h>
#include <assert.h>
#include "../solutions/tree_util.h"

Node *bst_search(Node *t, int key)
{
    while (t && t->val != key) t = key < t->val ? t->left : t->right;    /* iterative: recursion লাগে না */
    return t;
}

Node *bst_insert(Node *t, int key)                     /* duplicate উপেক্ষিত */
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
        if (!t->left)  { Node *r = t->right; free(t); return r; }   /* ক্ষেত্র 1 আর 2 */
        if (!t->right) { Node *l = t->left;  free(t); return l; }
        Node *s = bst_min(t->right);                               /* ক্ষেত্র 3: successor */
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
    t = bst_delete(t, 30);    /* একটি child (40) */
    t = bst_delete(t, 50);    /* দুটি child: root হয় 60 */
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
        if (it % 1000 == 0) {                          /* in-order ঠিক বিদ্যমান key হতে হবে, sorted */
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
