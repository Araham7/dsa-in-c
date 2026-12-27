/* Problem 25: Combination sum (reuse allowed). Distinct positive candidates.
 *   [2,3,6,7], 7 -> [2,2,3] [7];  [2,3,5], 8 -> [2,2,2,2] [2,3,3] [3,5]
 * Count cross-check: number of combinations = number of ways to make 'target'
 * as an unordered sum of candidates = the coin-change "number of ways" DP.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "common_rand.h"

static long long found;
static int cmp(const void *x, const void *y) { return *(const int *)x - *(const int *)y; }

void cs(const int *c, int n, int start, int rem)
{
    if (rem == 0) { found++; return; }
    for (int i = start; i < n; i++) {
        if (c[i] > rem) break;                 /* sorted: the rest are bigger */
        cs(c, n, i, rem - c[i]);               /* same i: reuse allowed */
    }
}

int main(void)
{
    int a[] = {2, 3, 6, 7};
    cs(a, 4, 0, 7); assert(found == 2);
    int b[] = {2, 3, 5};
    found = 0; cs(b, 3, 0, 8); assert(found == 3);

    for (int t = 0; t < 200; t++) {
        int n = rnd_range(1, 6), c[6], target = rnd_range(1, 40), k = 0;
        while (k < n) {                         /* distinct candidates */
            int v = rnd_range(1, 12), dup = 0;
            for (int j = 0; j < k; j++) if (c[j] == v) dup = 1;
            if (!dup) c[k++] = v;
        }
        qsort(c, n, sizeof(int), cmp);
        long long ways[41];
        memset(ways, 0, sizeof ways);
        ways[0] = 1;
        for (int i = 0; i < n; i++) for (int s = c[i]; s <= target; s++) ways[s] += ways[s - c[i]];
        found = 0;
        cs(c, n, 0, target);
        assert(found == ways[target]);
    }
    printf("p25 OK\n");
    return 0;
}
