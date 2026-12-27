/* उदाहरण 18: Node से गुज़रने वाले उत्तर - "एक चीज़ लौटाएँ, दूसरी record करें"।
 *
 * Diameter = किन्हीं दो nodes के बीच सबसे लंबे path पर EDGES की संख्या।
 * Node t से सबसे लंबा path = height(left) + height(right) edges।
 * एक post-order pass: हर call अपनी height parent को लौटाती है, और
 * global best को left + right से UPDATE करती है। O(n^2) की बजाय O(n)।
 *
 * Max path sum (मान ऋणात्मक हो सकते हैं): वही pattern -
 *   return  t->val + max(0, left का, right का best नीचे जाता path)   (path ऊपर fork नहीं हो सकता)
 *   record  t->val + max(0, left) + max(0, right)                  (path t पर मुड़ सकता है)
 * Brute force से जाँचा गया (nodes की सभी जोड़ियाँ, explicit path)।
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

/* brute force: nodes को parent links के साथ ऐरे में डालें, हर जोड़ी का path जाँचें */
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
            while (x != y) {                           /* गहरे वाले को तब तक चढ़ाएँ जब तक वे मिल न जाएँ */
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
