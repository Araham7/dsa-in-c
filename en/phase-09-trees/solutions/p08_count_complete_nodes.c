/* Problem 08: Count the nodes of a COMPLETE binary tree faster than O(n).
 * At a node, measure the leftmost depth and the rightmost depth (just walking
 * the edges, O(log n)). If they are equal, the subtree is PERFECT: 2^h - 1 nodes,
 * no need to look inside. Otherwise recurse into both children; one of them is
 * always perfect, so the recursion follows only one path.  O(log^2 n).
 * Checked against an O(n) count on complete trees of every size 0..1100.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "tree_util.h"

int count_complete(const Node *t)
{
    if (!t) return 0;
    int hl = 0, hr = 0;
    for (const Node *p = t; p; p = p->left) hl++;
    for (const Node *p = t; p; p = p->right) hr++;
    if (hl == hr) return (1 << hl) - 1;                /* perfect tree */
    return 1 + count_complete(t->left) + count_complete(t->right);
}

int main(void)
{
    int *a = malloc(1100 * sizeof(int));
    for (int i = 0; i < 1100; i++) a[i] = i;
    for (int n = 0; n <= 1100; n++) {                  /* the first n level-order slots, no gaps = complete */
        Node *t = tree_from_level(a, n);
        assert(count_complete(t) == n && tree_size(t) == n);
        tree_free(t);
    }
    free(a);
    printf("p08 OK\n");
    return 0;
}
