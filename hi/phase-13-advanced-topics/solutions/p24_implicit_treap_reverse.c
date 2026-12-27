/* प्रश्न 24: एक sequence जो हर एक O(log n) में support करे:
 *   reverse(l, r)      - segment a[l..r] उल्टा करें
 *   move_front(l, r)   - a[l..r] काटकर आगे चिपकाएँ
 *   sum(l, r)          - a[l..r] का sum
 * IMPLICIT treap: node की key उसकी POSITION है = उसके बाएँ की हर चीज़ का size,
 * कभी store नहीं होती। Count से split, वापस merge। Reversal LAZY है: node पर flag
 * मतलब "मेरा subtree mirror होना चाहिए"; अंदर देखने से पहले इसे नीचे push किया जाता है।
 * O(n) में वही operations करने वाले सादे ऐरे से जाँचा गया।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

typedef struct T { int val, pri, sz, rev; long long sum; struct T *l, *r; } T;
static int sz(T *t) { return t ? t->sz : 0; }
static long long sm(T *t) { return t ? t->sum : 0; }
static void upd(T *t) { t->sz = 1 + sz(t->l) + sz(t->r); t->sum = t->val + sm(t->l) + sm(t->r); }
static void push(T *t)
{
    if (t && t->rev) {
        T *x = t->l; t->l = t->r; t->r = x;
        if (t->l) t->l->rev ^= 1;
        if (t->r) t->r->rev ^= 1;
        t->rev = 0;
    }
}
static void split(T *t, int k, T **a, T **b)           /* a को पहले k तत्व मिलते हैं */
{
    if (!t) { *a = *b = NULL; return; }
    push(t);
    if (sz(t->l) < k) { split(t->r, k - sz(t->l) - 1, &t->r, b); *a = t; } else { split(t->l, k, a, &t->l); *b = t; }
    upd(t);
}
static T *merge(T *a, T *b)
{
    if (!a || !b) return a ? a : b;
    if (a->pri > b->pri) { push(a); a->r = merge(a->r, b); upd(a); return a; }
    push(b); b->l = merge(a, b->l); upd(b); return b;
}
T *reverse(T *t, int l, int r) { T *a, *b, *c; split(t, l, &a, &b); split(b, r - l + 1, &b, &c); b->rev ^= 1; return merge(merge(a, b), c); }
T *move_front(T *t, int l, int r) { T *a, *b, *c; split(t, l, &a, &b); split(b, r - l + 1, &b, &c); return merge(merge(b, a), c); }
long long sum(T **t, int l, int r) { T *a, *b, *c; split(*t, l, &a, &b); split(b, r - l + 1, &b, &c); long long s = sm(b); *t = merge(merge(a, b), c); return s; }
static void dump(T *t, int *out, int *k) { if (!t) return; push(t); dump(t->l, out, k); out[(*k)++] = t->val; dump(t->r, out, k); }
static void tfree(T *t) { if (t) { tfree(t->l); tfree(t->r); free(t); } }

int main(void)
{
    static int a[3000], tmp[3000], out[3000];
    for (int it = 0; it < 30; it++) {
        int n = rnd(1, 2000);
        T *root = NULL;
        for (int i = 0; i < n; i++) {
            a[i] = rnd(-100, 100);
            T *x = malloc(sizeof(T)); x->val = a[i]; x->pri = rnd(0, 1 << 30); x->rev = 0; x->l = x->r = NULL; upd(x);
            root = merge(root, x);
        }
        for (int op = 0; op < 2000; op++) {
            int l = rnd(0, n - 1), r = rnd(l, n - 1), t = rnd(0, 2);
            if (t == 0) { root = reverse(root, l, r); for (int i = l, j = r; i < j; i++, j--) { int x = a[i]; a[i] = a[j]; a[j] = x; } }
            else if (t == 1) {
                root = move_front(root, l, r);
                int k = 0;
                for (int i = l; i <= r; i++) tmp[k++] = a[i];
                for (int i = 0; i < l; i++) tmp[k++] = a[i];
                for (int i = 0; i < k; i++) a[i] = tmp[i];
            } else { long long s = 0; for (int i = l; i <= r; i++) s += a[i]; assert(sum(&root, l, r) == s); }
        }
        int k = 0;
        dump(root, out, &k);
        assert(k == n);
        for (int i = 0; i < n; i++) assert(out[i] == a[i]);
        tfree(root);
    }
    printf("p24 OK\n");
    return 0;
}
