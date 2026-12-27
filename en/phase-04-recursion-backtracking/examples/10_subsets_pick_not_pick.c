/*
 * 10_subsets_pick_not_pick.c
 * --------------------------
 * Topic : The PICK / NOT-PICK pattern. Generate every subset of {a[0..n-1]}.
 *
 * At index i we make ONE decision: include a[i] or not. Then move to i + 1.
 * When i == n, the decisions describe one complete subset -> print it.
 *
 *                      {}
 *              pick 1 /  \ skip 1
 *                {1}        {}
 *         pick 2 / \     / \
 *           {1,2} {1}  {2}  {}
 *          ...           (2^n leaves)
 *
 * Time O(2^n * n): 2^n subsets, up to n to print each.
 * The 'chosen' array works like a stack: push before recursing, pop after
 * (that "pop" is the BACKTRACKING step).
 */

#include <stdio.h>
#include <assert.h>

static int count;

void subsets(const int *a, int n, int i, int *chosen, int k)
{
    if (i == n) {                                 /* all decisions made */
        printf("{");
        for (int j = 0; j < k; j++) printf(j ? ",%d" : "%d", chosen[j]);
        printf("} ");
        count++;
        return;
    }
    chosen[k] = a[i];                             /* PICK a[i] */
    subsets(a, n, i + 1, chosen, k + 1);
    subsets(a, n, i + 1, chosen, k);              /* NOT PICK a[i] (k unchanged = undo) */
}

/* Same tree, but only COUNT subsets whose sum equals target */
int count_sum(const int *a, int n, int i, int target)
{
    if (i == n) return target == 0;
    return count_sum(a, n, i + 1, target - a[i])  /* pick */
         + count_sum(a, n, i + 1, target);        /* not pick */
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
