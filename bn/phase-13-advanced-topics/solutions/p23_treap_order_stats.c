/* সমস্যা 23: Treap (split / merge ধরন) দিয়ে order statistics-সহ MULTISET:
 *   insert(x), x-এর একটি copy erase, kth(k) = k-তম ক্ষুদ্রতম (1-based),
 *   rank(x) = কতগুলো উপাদান < x।
 * প্রতিটি node একটি random priority (heap order) আর একটি subtree size (kth/rank-এর জন্য) রাখে।
 * Sorted অ্যারে দিয়ে যাচাই।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

typedef struct T { int key, pri, sz; struct T *l, *r; } T;
static int sz(T *t) { return t ? t->sz : 0; }
static void upd(T *t) { if (t) t->sz = 1 + sz(t->l) + sz(t->r); }

static void split(T *t, int x, T **a, T **b)           /* a: key < x, b: key >= x */
{
    if (!t) { *a = *b = NULL; return; }
    if (t->key < x) { split(t->r, x, &t->r, b); *a = t; } else { split(t->l, x, a, &t->l); *b = t; }
    upd(t);
}
static T *merge(T *a, T *b)                            /* a-র প্রতিটি key <= b-র প্রতিটি key */
{
    if (!a || !b) return a ? a : b;
    if (a->pri > b->pri) { a->r = merge(a->r, b); upd(a); return a; }
    b->l = merge(a, b->l); upd(b); return b;
}
T *insert(T *t, int x)
{
    T *n = malloc(sizeof(T)), *a, *b;
    n->key = x; n->pri = rnd(0, 1 << 30); n->sz = 1; n->l = n->r = NULL;
    split(t, x, &a, &b);
    return merge(merge(a, n), b);
}
T *erase_one(T *t, int x)
{
    if (!t) return NULL;
    if (t->key == x) { T *r = merge(t->l, t->r); free(t); return r; }
    if (x < t->key) t->l = erase_one(t->l, x); else t->r = erase_one(t->r, x);
    upd(t);
    return t;
}
int kth(T *t, int k) { for (;;) { int L = sz(t->l); if (k <= L) t = t->l; else if (k == L + 1) return t->key; else { k -= L + 1; t = t->r; } } }
int rank_lt(T *t, int x) { int r = 0; while (t) { if (t->key < x) { r += sz(t->l) + 1; t = t->r; } else t = t->l; } return r; }
void tfree(T *t) { if (t) { tfree(t->l); tfree(t->r); free(t); } }

int main(void)
{
    static int a[30000];
    int n = 0;
    T *root = NULL;
    for (int op = 0; op < 150000; op++) {
        int t = rnd(0, 3), x = rnd(0, 500);
        if (t == 0) { root = insert(root, x); int p = n; while (p && a[p - 1] > x) { a[p] = a[p - 1]; p--; } a[p] = x; n++; }
        else if (t == 1) {
            int p = 0; while (p < n && a[p] < x) p++;
            if (p < n && a[p] == x) { for (int i = p; i < n - 1; i++) a[i] = a[i + 1]; n--; }
            root = erase_one(root, x);                 /* না থাকলে কিছু নয় */
        }
        else if (t == 2 && n) { int k = rnd(1, n); assert(kth(root, k) == a[k - 1]); }
        else { int p = 0; while (p < n && a[p] < x) p++; assert(rank_lt(root, x) == p); }
        assert(sz(root) == n);
    }
    tfree(root);
    printf("p23 OK\n");
    return 0;
}
