/* উদাহরণ 18: Node দিয়ে যাওয়া উত্তর - "একটি ফেরত দাও, অন্যটি record করো"।
 *
 * Diameter = যেকোনো দুটি node-এর মধ্যে দীর্ঘতম path-এ EDGE-এর সংখ্যা।
 * Node t দিয়ে দীর্ঘতম path = height(left) + height(right)টি edge।
 * একটি post-order pass: প্রতিটি call তার height parent-কে ফেরত দেয়, আর
 * global best-কে left + right দিয়ে UPDATE করে। O(n^2)-এর বদলে O(n)।
 *
 * Max path sum (মান ঋণাত্মক হতে পারে): একই pattern -
 *   return  t->val + max(0, left-এর, right-এর best নিম্নমুখী path)   (path ওপরে fork হতে পারে না)
 *   record  t->val + max(0, left) + max(0, right)                  (path t-তে বাঁকতে পারে)
 * Brute force দিয়ে যাচাই (node-এর সব জোড়া, explicit path)।
 */
#include <stdio.h>
#include <limits.h>
#include <assert.h>
#include "../solutions/tree_util.h"

static int best_diam;
static int height_diam(const Node *t)
{
    if (!t) return 0;
    int l = height_diam(t->left), r = height_diam(t->right);
    if (l + r > best_diam) best_diam = l + r;          /* record */
    return 1 + (l > r ? l : r);                        /* return */
}
int diameter(const Node *t) { best_diam = 0; height_diam(t); return best_diam; }

static long long best_sum;
static long long down(const Node *t)
{
    if (!t) return 0;
    long long l = down(t->left), r = down(t->right);
    if (l < 0) l = 0;
    if (r < 0) r = 0;
    if (t->val + l + r > best_sum) best_sum = t->val + l + r;
    return t->val + (l > r ? l : r);
}
long long max_path_sum(const Node *t) { best_sum = LLONG_MIN; down(t); return best_sum; }

/* brute force: node-গুলো parent link-সহ অ্যারেতে রাখো, প্রতিটি জোড়ার path যাচাই করো */
static const Node *nodes[200]; static int par[200], dep[200], cnt;
static void collect(const Node *t, int p, int d) { if (!t) return; int me = cnt++; nodes[me] = t; par[me] = p; dep[me] = d; collect(t->left, me, d + 1); collect(t->right, me, d + 1); }

int main(void)
{
    int a[] = {1, 2, 3, 4, 5};
    Node *t = tree_from_level(a, 5);
    assert(diameter(t) == 3);                          /* 4-2-1-3 */
    tree_free(t);
    int b[] = {-10, 9, 20, NIL, NIL, 15, 7};
    t = tree_from_level(b, 7);
    assert(max_path_sum(t) == 42);                     /* 15-20-7 */
    tree_free(t);

    for (int it = 0; it < 300; it++) {
        int n = rnd(1, 150);
        t = random_tree(n, -20, 20);
        cnt = 0;
        collect(t, -1, 0);
        int bd = 0; long long bs = LLONG_MIN;
        for (int u = 0; u < cnt; u++) for (int v = u; v < cnt; v++) {
            int x = u, y = v, edges = 0;
            long long s = 0;
            while (x != y) {                           /* গভীরটিকে ওপরে তোলো যতক্ষণ না মেলে */
                if (dep[x] >= dep[y]) { s += nodes[x]->val; x = par[x]; } else { s += nodes[y]->val; y = par[y]; }
                edges++;
            }
            s += nodes[x]->val;
            if (edges > bd) bd = edges;
            if (s > bs) bs = s;
        }
        assert(diameter(t) == bd && max_path_sum(t) == bs);
        tree_free(t);
    }
    printf("diameter and max path sum OK\n");
    return 0;
}
