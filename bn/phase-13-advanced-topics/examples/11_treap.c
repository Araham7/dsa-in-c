/* উদাহরণ 11: TREAP = tree + heap: SPLIT আর MERGE দিয়ে তৈরি randomised balanced BST।
 *
 * প্রতিটি node-এর একটি key (BST order) আর একটি random PRIORITY (heap order: parent-এর
 * priority > children-এর)। Random priority আকারকে random BST বানায়: প্রত্যাশিত
 * depth O(log n), AVL-এর মতো rotation-এর ক্ষেত্র-বিশ্লেষণ ছাড়া।
 *   split(t, k) -> (keys < k, keys >= k)
 *   merge(a, b) -> একটি treap (a-র সব key < b-র সব key): বেশি priority-র root জেতে
 *   insert = split + merge(merge(L, node), R);  erase = দুবার split, মাঝেরটি বাদ
 * Subtree SIZE store করলে O(log n)-এ k-তম ক্ষুদ্রতম আর rank পাওয়া যায়।
 * Key-র বদলে অবস্থানে একই split/merge "implicit treap" দেয়:
 * O(log n) insert-at-position, delete, range reverse-সহ sequence (সমস্যা 24)।
 * Sorted অ্যারে দিয়ে যাচাই।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

typedef struct T { int key, pri, size; struct T *l, *r; } T;
static int sz(T *t) { return t ? t->size : 0; }
static void upd(T *t) { if (t) t->size = 1 + sz(t->l) + sz(t->r); }

void split(T *t, int k, T **a, T **b)                  /* a: key < k, b: key >= k */
{
    if (!t) { *a = *b = NULL; return; }
    if (t->key < k) { split(t->r, k, &t->r, b); *a = t; }
    else { split(t->l, k, a, &t->l); *b = t; }
    upd(t);
}
T *merge(T *a, T *b)
{
    if (!a || !b) return a ? a : b;
    if (a->pri > b->pri) { a->r = merge(a->r, b); upd(a); return a; }
    b->l = merge(a, b->l); upd(b); return b;
}
T *insert(T *t, int key)                               /* duplicate উপেক্ষিত */
{
    T *a, *b, *c;
    split(t, key, &a, &b);
    split(b, key + 1, &b, &c);                         /* b = ঠিক সেই key, থাকলে */
    if (!b) { b = malloc(sizeof *b); b->key = key; b->pri = rnd(0, 1 << 30); b->size = 1; b->l = b->r = NULL; }
    return merge(merge(a, b), c);
}
T *erase(T *t, int key)
{
    T *a, *b, *c;
    split(t, key, &a, &b);
    split(b, key + 1, &b, &c);
    free(b);                                           /* সর্বোচ্চ একটি node */
    return merge(a, c);
}
int kth(T *t, int k)                                   /* 1-based */
{
    while (t) {
        int L = sz(t->l);
        if (k <= L) t = t->l; else if (k == L + 1) return t->key; else { k -= L + 1; t = t->r; }
    }
    return -1;
}
int count_less(T *t, int x) { int r = 0; while (t) { if (x <= t->key) t = t->l; else { r += sz(t->l) + 1; t = t->r; } } return r; }
static int depth(T *t) { if (!t) return 0; int a = depth(t->l), b = depth(t->r); return 1 + (a > b ? a : b); }
static void tfree(T *t) { if (!t) return; tfree(t->l); tfree(t->r); free(t); }

int main(void)
{
    T *t = NULL;
    for (int i = 0; i < 100000; i++) t = insert(t, i);   /* sorted insert: এখনও balanced */
    printf("100000 sorted inserts -> treap depth %d\n", depth(t));
    assert(depth(t) < 60 && kth(t, 12345) == 12344);
    tfree(t);
    t = NULL;
    static char present[3000];
    for (int it = 0; it < 50000; it++) {
        int k = rnd(0, 2999);
        if (rnd(0, 2)) { t = insert(t, k); present[k] = 1; } else { t = erase(t, k); present[k] = 0; }
        if (it % 100 == 0) {
            int sorted[3000], n = 0;
            for (int v = 0; v < 3000; v++) if (present[v]) sorted[n++] = v;
            assert(sz(t) == n);
            for (int q = 0; q < 10 && n; q++) { int kk = rnd(1, n); assert(kth(t, kk) == sorted[kk - 1]); }
            for (int q = 0; q < 10; q++) { int x = rnd(-5, 3005), w = 0; while (w < n && sorted[w] < x) w++; assert(count_less(t, x) == w); }
        }
    }
    tfree(t);
    printf("treap OK\n");
    return 0;
}
