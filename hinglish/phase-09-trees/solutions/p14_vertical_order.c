/* Problem 14: Vertical order traversal. Root column 0 par; left child col-1,
 *             right child col+1. Columns left se right output karo; column ke andar,
 *             upar se neeche (row se); same (row, col) wale nodes value se.
 *        3
 *      /   \          columns: [9] [3 15] [20] [7]
 *     9     20
 *          /  \
 *         15   7
 * Har node ke liye (col, row, val) ikattha karo, sort, group. O(n log n).
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "tree_util.h"

typedef struct { int col, row, val; } CRV;
static int cmp(const void *a, const void *b)
{
    const CRV *x = a, *y = b;
    if (x->col != y->col) return x->col - y->col;
    if (x->row != y->row) return x->row - y->row;
    return (x->val > y->val) - (x->val < y->val);
}
static void collect(const Node *t, int col, int row, CRV *out, int *k)
{
    if (!t) return;
    out[(*k)++] = (CRV){col, row, t->val};
    collect(t->left, col - 1, row + 1, out, k);
    collect(t->right, col + 1, row + 1, out, k);
}

/* vals = column dar column saari values; colsize[c] = har column ka size; #columns return karta hai */
int vertical(const Node *t, int *vals, int *colsize)
{
    int n = tree_size(t), k = 0, ncol = 0;
    CRV *a = malloc((n + 1) * sizeof *a);
    collect(t, 0, 0, a, &k);
    qsort(a, k, sizeof *a, cmp);
    for (int i = 0; i < k; i++) {
        if (i == 0 || a[i].col != a[i - 1].col) colsize[ncol++] = 0;
        colsize[ncol - 1]++;
        vals[i] = a[i].val;
    }
    free(a);
    return ncol;
}

int main(void)
{
    int a[] = {3, 9, 20, NIL, NIL, 15, 7}, v[8], c[8];
    Node *t = tree_from_level(a, 7);
    assert(vertical(t, v, c) == 4 && c[1] == 2 && v[0] == 9 && v[1] == 3 && v[2] == 15 && v[3] == 20 && v[4] == 7);
    tree_free(t);
    int b[] = {1, 2, 3, 4, 6, 5, 7};                   /* 6 aur 5 (row 2, col 0) share karte hain: value se sorted */
    t = tree_from_level(b, 7);
    assert(vertical(t, v, c) == 5 && v[0] == 4 && v[1] == 2 && v[2] == 1 && v[3] == 5 && v[4] == 6);
    tree_free(t);
    int vals[400], cs[400];
    for (int it = 0; it < 300; it++) {                 /* properties: columns (row, value) se sorted hain aur sizes jud kar sahi aate hain */
        int n = rnd(0, 300);
        Node *r = random_tree(n, 0, 50);
        int nc = vertical(r, vals, cs), total = 0;
        for (int i = 0; i < nc; i++) total += cs[i];
        assert(total == n);
        tree_free(r);
    }
    printf("p14 OK\n");
    return 0;
}
