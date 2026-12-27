/* উদাহরণ 07: AVL tree - একটি SELF-BALANCING BST।
 *
 * প্রতিটি node তার height রাখে। Balance factor = height(left) - height(right)
 * {-1, 0, +1}-এ থাকতে হবে। Insert/delete-এর পর আবার ওপরে চলো; যেখানে
 * balance +2 বা -2 হয়, ROTATION দিয়ে ঠিক করো:
 *
 *   LL case (left child left-heavy)   -> node-এ RIGHT rotate
 *   RR case                              -> rotate LEFT
 *   LR case (left child right-heavy)  -> child-এ LEFT rotate, তারপর node-এ RIGHT
 *   RL case                              -> child-এ RIGHT rotate, তারপর node-এ LEFT
 *
 *   rotate right at y:          y                x
 *                              / \              / \
 *                             x   C    --->    A   y
 *                            / \                  / \
 *                           A   B                B   C
 *   (in-order A x B y C অপরিবর্তিত - এখনো valid BST)
 *
 * Height <= 1.44 log2(n+2) থাকে, তাই প্রতিটি অপারেশন O(log n) নিশ্চিত।
 * Demo: 1..100000 sorted ক্রমে insert করো (plain BST height 100000-এর chain
 * হয়ে যেত), তারপর reference-এর সাথে যাচাই করা random insert/delete।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

typedef struct AVL { int key, h; struct AVL *left, *right; } AVL;

static int h(const AVL *t) { return t ? t->h : 0; }
static void fix_height(AVL *t) { int a = h(t->left), b = h(t->right); t->h = 1 + (a > b ? a : b); }
static int balance(const AVL *t) { return h(t->left) - h(t->right); }

static AVL *rot_right(AVL *y)
{
    AVL *x = y->left;
    y->left = x->right;           /* B অন্য দিকে যায় */
    x->right = y;
    fix_height(y); fix_height(x); /* আগে y: এখন এটি x-এর নিচে */
    return x;
}
static AVL *rot_left(AVL *x)
{
    AVL *y = x->right;
    x->right = y->left;
    y->left = x;
    fix_height(x); fix_height(y);
    return y;
}

static AVL *rebalance(AVL *t)
{
    fix_height(t);
    int b = balance(t);
    if (b > 1) {                                       /* left heavy */
        if (balance(t->left) < 0) t->left = rot_left(t->left);     /* LR -> LL */
        return rot_right(t);
    }
    if (b < -1) {                                      /* right heavy */
        if (balance(t->right) > 0) t->right = rot_right(t->right); /* RL -> RR */
        return rot_left(t);
    }
    return t;
}

AVL *avl_insert(AVL *t, int key)
{
    if (!t) { AVL *n = malloc(sizeof *n); n->key = key; n->h = 1; n->left = n->right = NULL; return n; }
    if (key < t->key) t->left = avl_insert(t->left, key);
    else if (key > t->key) t->right = avl_insert(t->right, key);
    else return t;                                     /* duplicate: কিছু করার নেই */
    return rebalance(t);
}

static AVL *remove_min(AVL *t, AVL **min_out)          /* ক্ষুদ্রতম node আলাদা করো */
{
    if (!t->left) { *min_out = t; return t->right; }
    t->left = remove_min(t->left, min_out);
    return rebalance(t);
}

AVL *avl_delete(AVL *t, int key)
{
    if (!t) return NULL;
    if (key < t->key) t->left = avl_delete(t->left, key);
    else if (key > t->key) t->right = avl_delete(t->right, key);
    else {
        AVL *l = t->left, *r = t->right;
        free(t);
        if (!r) return l;
        AVL *m;
        r = remove_min(r, &m);                         /* successor node-এর জায়গা নেয় */
        m->left = l; m->right = r;
        return rebalance(m);
    }
    return rebalance(t);
}

int avl_contains(const AVL *t, int key) { while (t && t->key != key) t = key < t->key ? t->left : t->right; return t != NULL; }
void avl_free(AVL *t) { if (!t) return; avl_free(t->left); avl_free(t->right); free(t); }

/* BST ক্রম, রাখা height আর |balance| <= 1 যাচাই করে; height ফেরত দেয় */
static int check(const AVL *t, long long lo, long long hi)
{
    if (!t) return 0;
    assert(t->key > lo && t->key < hi);
    int a = check(t->left, lo, t->key), b = check(t->right, t->key, hi);
    assert(a - b >= -1 && a - b <= 1);
    assert(t->h == 1 + (a > b ? a : b));
    return t->h;
}
static int count(const AVL *t) { return t ? 1 + count(t->left) + count(t->right) : 0; }

int main(void)
{
    AVL *t = NULL;
    for (int i = 1; i <= 100000; i++) t = avl_insert(t, i);
    printf("100000 sorted inserts -> AVL height %d (plain BST: 100000)\n", check(t, 0, 1LL << 40));
    avl_free(t);

    t = NULL;
    static char present[5000];
    for (int it = 0; it < 100000; it++) {
        int k = rnd(0, 4999);
        if (rnd(0, 2)) { t = avl_insert(t, k); present[k] = 1; }
        else { t = avl_delete(t, k); present[k] = 0; }
        assert(avl_contains(t, k) == present[k]);
        if (it % 5000 == 0) check(t, -1, 1LL << 40);
    }
    int n = 0;
    for (int i = 0; i < 5000; i++) n += present[i];
    assert(n == count(t));
    printf("random AVL: %d keys, height %d\n", n, check(t, -1, 1LL << 40));
    avl_free(t);
    return 0;
}
