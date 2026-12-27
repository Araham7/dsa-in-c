/* Problem 08: COMPLETE binary tree ke nodes O(n) se tez gino.
 * Ek node par, sabse left depth aur sabse right depth maapo (bas edges par
 * chalkar, O(log n)). Agar barabar hain, subtree PERFECT hai: 2^h - 1 nodes,
 * andar dekhne ki zaroorat nahi. Warna dono children mein recurse karo; unmein se ek
 * hamesha perfect hota hai, isliye recursion sirf ek path follow karti hai.  O(log^2 n).
 * Har size 0..1100 ke complete trees par O(n) count se jaancha gaya.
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
    for (int n = 0; n <= 1100; n++) {                  /* pehle n level-order slots, koi khaali jagah nahi = complete */
        Node *t = tree_from_level(a, n);
        assert(count_complete(t) == n && tree_size(t) == n);
        tree_free(t);
    }
    free(a);
    printf("p08 OK\n");
    return 0;
}
