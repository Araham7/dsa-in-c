/* tree_util.h - Phase 9-এর উদাহরণ আর সমাধানের ভাগ করা ছোট helper।
 *
 *   Node *t = tree_from_level(arr, n);   LeetCode-style level order থেকে বানাও,
 *                                        NIL অনুপস্থিত child চিহ্নিত করে:
 *                                        {3, 9, 20, NIL, NIL, 15, 7}
 *   tree_free(t);  tree_size(t);  tree_height(t);  tree_equal(a, b);
 *   Node *b = random_bst(n, lo, hi);     পরীক্ষার জন্য random BST (distinct key)
 *   Node *r = random_tree(n, lo, hi);    random মান-সহ random আকার
 *   tree_inorder(t, out) -> count        out[]-এ in-order মান
 *   tree_print(t)                        পাশ থেকে ছবি (right subtree ওপরে)
 * সবকিছু static inline, তাই include করলে কখনো "unused" warning আসে না।
 */
#ifndef TREE_UTIL_H
#define TREE_UTIL_H
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include "rnd.h"

#define NIL INT_MIN
typedef struct Node { int val; struct Node *left, *right; } Node;

static inline Node *new_node(int v) { Node *n = malloc(sizeof *n); n->val = v; n->left = n->right = NULL; return n; }

static inline void tree_free(Node *t) { if (!t) return; tree_free(t->left); tree_free(t->right); free(t); }
static inline int tree_size(const Node *t) { return t ? 1 + tree_size(t->left) + tree_size(t->right) : 0; }
static inline int tree_height(const Node *t)        /* দীর্ঘতম root-to-leaf path-এ NODE-এর সংখ্যা; ফাঁকা = 0 */
{
    if (!t) return 0;
    int a = tree_height(t->left), b = tree_height(t->right);
    return 1 + (a > b ? a : b);
}
static inline int tree_equal(const Node *a, const Node *b)
{
    if (!a || !b) return a == b;
    return a->val == b->val && tree_equal(a->left, b->left) && tree_equal(a->right, b->right);
}

/* level-order build: child-এর অপেক্ষায় থাকা node-এর queue */
static inline Node *tree_from_level(const int *a, int n)
{
    if (n == 0 || a[0] == NIL) return NULL;
    Node **q = malloc(n * sizeof *q);
    int head = 0, tail = 0, i = 1;
    Node *root = new_node(a[0]);
    q[tail++] = root;
    while (i < n && head < tail) {
        Node *p = q[head++];
        if (i < n && a[i] != NIL) { p->left = new_node(a[i]); q[tail++] = p->left; }
        i++;
        if (i < n && a[i] != NIL) { p->right = new_node(a[i]); q[tail++] = p->right; }
        i++;
    }
    free(q);
    return root;
}

static inline int tree_inorder(const Node *t, int *out)
{
    if (!t) return 0;
    int k = tree_inorder(t->left, out);
    out[k++] = t->val;
    return k + tree_inorder(t->right, out + k);
}

static inline Node *bst_insert_plain(Node *t, int v)   /* balancing নেই; duplicate right-এ যায় */
{
    if (!t) return new_node(v);
    if (v < t->val) t->left = bst_insert_plain(t->left, v);
    else t->right = bst_insert_plain(t->right, v);
    return t;
}

static inline Node *random_bst(int n, int lo, int hi)  /* n-টি distinct key (hi-lo+1 >= n লাগে) */
{
    Node *t = NULL;
    int *used = calloc(hi - lo + 1, sizeof(int));
    for (int k = 0; k < n; ) {
        int v = rnd(lo, hi);
        if (used[v - lo]) continue;
        used[v - lo] = 1; k++;
        t = bst_insert_plain(t, v);
    }
    free(used);
    return t;
}

static inline Node *random_tree(int n, int lo, int hi) /* random আকার: n-1 child-দের মধ্যে ভাগ করো */
{
    if (n <= 0) return NULL;
    Node *t = new_node(rnd(lo, hi));
    int l = rnd(0, n - 1);
    t->left = random_tree(l, lo, hi);
    t->right = random_tree(n - 1 - l, lo, hi);
    return t;
}

static inline void tree_print_rec(const Node *t, int depth)
{
    if (!t) return;
    tree_print_rec(t->right, depth + 1);
    printf("%*s%d\n", 4 * depth, "", t->val);
    tree_print_rec(t->left, depth + 1);
}
static inline void tree_print(const Node *t) { tree_print_rec(t, 0); }
#endif
