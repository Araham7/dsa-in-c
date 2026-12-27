/* Problem 05: Zigzag level order: level 0 left->right, level 1 right->left, ...
 *       3
 *     /   \        -> [3] [20 9] [15 7]
 *    9     20
 *         /  \
 *        15   7
 * Ek baar mein ek level BFS; har level ki values uski row mein ya to
 * aage se ya peeche se likho. Output: flattened values + level sizes.
 * Iske khilaaf jaancha: normal levels ikattha karo, phir har odd level ulto.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "tree_util.h"

int zigzag(const Node *t, int *vals, int *sizes)      /* levels ki sankhya return karta hai */
{
    if (!t) return 0;
    int n = tree_size(t), head = 0, tail = 0, lv = 0, k = 0;
    const Node **q = malloc(n * sizeof *q);
    q[tail++] = t;
    while (head < tail) {
        int w = tail - head;
        for (int i = 0; i < w; i++) {
            const Node *p = q[head++];
            int at = lv % 2 == 0 ? i : w - 1 - i;      /* odd level: peeche se bharo */
            vals[k + at] = p->val;
            if (p->left) q[tail++] = p->left;
            if (p->right) q[tail++] = p->right;
        }
        sizes[lv++] = w;
        k += w;
    }
    free(q);
    return lv;
}

/* reference: recursion se har node ka level, phir group */
static void levels(const Node *t, int d, int *lvl_of, int *val, int *k) { if (!t) return; lvl_of[*k] = d; val[(*k)++] = t->val; levels(t->left, d + 1, lvl_of, val, k); levels(t->right, d + 1, lvl_of, val, k); }

int main(void)
{
    int a[] = {3, 9, 20, NIL, NIL, 15, 7}, v[16], s[16];
    Node *t = tree_from_level(a, 7);
    assert(zigzag(t, v, s) == 3 && v[0] == 3 && v[1] == 20 && v[2] == 9 && v[3] == 15 && v[4] == 7);
    tree_free(t);
    int vals[400], sizes[400], lv[400], pv[400], want[400];
    for (int it = 0; it < 500; it++) {
        int n = rnd(0, 300), k = 0;
        Node *r = random_tree(n, 0, 999);
        int L = zigzag(r, vals, sizes);
        levels(r, 0, lv, pv, &k);                      /* pre-order ek level ke andar left-to-right kram rakhta hai */
        int pos = 0;
        for (int d = 0; d < L; d++) {
            int cnt = 0;
            for (int i = 0; i < k; i++) if (lv[i] == d) want[pos + cnt++] = pv[i];
            assert(cnt == sizes[d]);
            for (int i = 0; i < cnt; i++) assert(vals[pos + i] == (d % 2 ? want[pos + cnt - 1 - i] : want[pos + i]));
            pos += cnt;
        }
        assert(pos == n);
        tree_free(r);
    }
    printf("p05 OK\n");
    return 0;
}
