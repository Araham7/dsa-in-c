/*
 * 10_subsets_pick_not_pick.c
 * --------------------------
 * Topic : PICK / NOT-PICK pattern. {a[0..n-1]} ka har subset banao.
 *
 * Index i par hum EK faisla lete hain: a[i] shaamil karein ya nahi. Phir i + 1 par jaate hain.
 * Jab i == n, faisle ek poora subset batate hain -> use print karo.
 *
 *                      {}
 *              1 lo /  \ 1 chhodo
 *                {1}        {}
 *         pick 2 / \     / \
 *           {1,2} {1}  {2}  {}
 *          ...           (2^n leaves)
 *
 * Time O(2^n * n): 2^n subsets, har ek print karne mein n tak.
 * 'chosen' array stack ki tarah kaam karta hai: recurse se pehle push, baad mein pop
 * (woh "pop" hi BACKTRACKING step hai).
 */

#include <stdio.h>
#include <assert.h>

static int count;

void subsets(const int *a, int n, int i, int *chosen, int k)
{
    if (i == n) {                                 /* saare faisle ho gaye */
        printf("{");
        for (int j = 0; j < k; j++) printf(j ? ",%d" : "%d", chosen[j]);
        printf("} ");
        count++;
        return;
    }
    chosen[k] = a[i];                             /* a[i] LO */
    subsets(a, n, i + 1, chosen, k + 1);
    subsets(a, n, i + 1, chosen, k);              /* a[i] MAT LO (k unchanged = undo) */
}

/* Wahi tree, par sirf woh subsets GINO jinka jod target ke barabar hai */
int count_sum(const int *a, int n, int i, int target)
{
    if (i == n) return target == 0;
    return count_sum(a, n, i + 1, target - a[i])  /* lo */
         + count_sum(a, n, i + 1, target);        /* mat lo */
}

int main(void)
{
    int a[] = {1, 2, 3}, chosen[3];
    subsets(a, 3, 0, chosen, 0);
    printf("\n%d subsets\n", count);
    assert(count == 8);

    int b[] = {2, 3, 5, 6, 8, 10};
    printf("subsets of {2,3,5,6,8,10} with sum 10: %d\n", count_sum(b, 6, 0, 10));
    assert(count_sum(b, 6, 0, 10) == 3);          /* {2,8} {10} {2,3,5} */
    return 0;
}
