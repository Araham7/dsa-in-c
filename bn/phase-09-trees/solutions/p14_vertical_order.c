/* সমস্যা 14: Vertical order traversal। Root column 0-তে; left child col-1,
 *             right child col+1। Column বাঁ থেকে ডানে output করো; column-এর ভেতরে
 *             ওপর থেকে নিচে (row অনুযায়ী); একই (row, col)-এর node মান অনুযায়ী।
 *        3
 *      /   \          columns: [9] [3 15] [20] [7]
 *     9     20
 *          /  \
 *         15   7
 * প্রতিটি node-এর (col, row, val) জড়ো করো, sort, group। O(n log n)।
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

/* vals = column ধরে সব মান; colsize[c] = প্রতিটি column-এর আকার; #columns ফেরত দেয় */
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
    int b[] = {1, 2, 3, 4, 6, 5, 7};                   /* 6 আর 5 (row 2, col 0) ভাগ করে: মান অনুযায়ী sorted */
    t = tree_from_level(b, 7);
    assert(vertical(t, v, c) == 5 && v[0] == 4 && v[1] == 2 && v[2] == 1 && v[3] == 5 && v[4] == 6);
    tree_free(t);
    int vals[400], cs[400];
    for (int it = 0; it < 300; it++) {                 /* বৈশিষ্ট্য: column (row, value) অনুযায়ী sorted আর আকারের যোগফল মেলে */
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
