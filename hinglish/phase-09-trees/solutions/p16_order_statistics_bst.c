/* Problem 16: ORDER-STATISTIC BST: har node apne subtree ka size bhi rakhta hai.
 *   select(k): k-th smallest (1-based)   rank(x): kitni keys < x
 * Dono ek root-to-leaf path par chalte hain: O(height), O(k) nahi.
 *   L = size(t->left) ke saath node t par select:
 *     k <= L      -> left jao
 *     k == L + 1  -> t
 *     warna       -> k - L - 1 ke saath right jao
 * Insert/delete wapas upar aate waqt sizes update rakhte hain.
 * (Height O(log n) banaane ke liye AVL ke saath milao.) Sorted array se jaancha gaya.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

typedef struct S { int key, size; struct S *l, *r; } S;
static int sz(const S *t) { return t ? t->size : 0; }
static void upd(S *t) { t->size = 1 + sz(t->l) + sz(t->r); }

S *ins(S *t, int k)
{
    if (!t) { S *n = malloc(sizeof *n); n->key = k; n->size = 1; n->l = n->r = NULL; return n; }
    if (k < t->key) t->l = ins(t->l, k); else if (k > t->key) t->r = ins(t->r, k);
    upd(t);
    return t;
}
S *del(S *t, int k)
{
    if (!t) return NULL;
    if (k < t->key) t->l = del(t->l, k);
    else if (k > t->key) t->r = del(t->r, k);
    else {
        if (!t->l || !t->r) { S *c = t->l ? t->l : t->r; free(t); return c; }
        S *m = t->r;
        while (m->l) m = m->l;
        t->key = m->key;
        t->r = del(t->r, m->key);
    }
    upd(t);
    return t;
}
int select_k(const S *t, int k)
{
    while (t) {
        int L = sz(t->l);
        if (k <= L) t = t->l;
        else if (k == L + 1) return t->key;
        else { k -= L + 1; t = t->r; }
    }
    return -1;
}
int rank_of(const S *t, int x)                         /* keys < x ki sankhya */
{
    int r = 0;
    while (t) {
        if (x <= t->key) t = t->l;
        else { r += sz(t->l) + 1; t = t->r; }
    }
    return r;
}
static void sfree(S *t) { if (!t) return; sfree(t->l); sfree(t->r); free(t); }

int main(void)
{
    S *t = NULL;
    static char present[2000];
    for (int it = 0; it < 30000; it++) {
        int k = rnd(0, 1999);
        if (rnd(0, 2)) { t = ins(t, k); present[k] = 1; } else { t = del(t, k); present[k] = 0; }
        if (it % 50 == 0) {
            int sorted[2000], n = 0;
            for (int v = 0; v < 2000; v++) if (present[v]) sorted[n++] = v;
            assert(sz(t) == n);
            for (int q = 0; q < 20 && n; q++) { int kk = rnd(1, n); assert(select_k(t, kk) == sorted[kk - 1]); }
            for (int q = 0; q < 20; q++) {
                int x = rnd(-5, 2005), want = 0;
                while (want < n && sorted[want] < x) want++;
                assert(rank_of(t, x) == want);
            }
        }
    }
    sfree(t);
    printf("p16 OK\n");
    return 0;
}
