/* Problem 19: Does any subset of POSITIVE numbers sum exactly to target?
 *             Stop as soon as one is found.
 * Pruning ideas:
 *   - sort DESCENDING so big numbers are tried first (reach the target faster)
 *   - if remaining < 0 -> dead branch
 *   - if remaining > sum of all numbers not yet considered -> can't reach -> dead
 * Cross-checked with a DP over sums.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "common_rand.h"

static long long suffix[64];
static long long nodes;

int can(const int *a, int n, int i, long long rem)
{
    nodes++;
    if (rem == 0) return 1;
    if (i == n || rem < 0 || rem > suffix[i]) return 0;     /* prune */
    return can(a, n, i + 1, rem - a[i]) || can(a, n, i + 1, rem);   /* || stops at the first success */
}

static int desc(const void *x, const void *y) { return *(const int *)y - *(const int *)x; }

int subset_sum(int *a, int n, long long target)
{
    qsort(a, n, sizeof *a, desc);
    suffix[n] = 0;
    for (int i = n - 1; i >= 0; i--) suffix[i] = suffix[i + 1] + a[i];
    return can(a, n, 0, target);
}

int main(void)
{
    int a[] = {3, 34, 4, 12, 5, 2};
    assert(subset_sum(a, 6, 9) && !subset_sum(a, 6, 30));
    int r[30];
    for (int t = 0; t < 300; t++) {
        int n = rnd_range(1, 30), target = rnd_range(1, 400);
        for (int i = 0; i < n; i++) r[i] = rnd_range(1, 40);
        char dp[2001];
        memset(dp, 0, sizeof dp);
        dp[0] = 1;
        for (int i = 0; i < n; i++) for (int s = 2000; s >= r[i]; s--) if (dp[s - r[i]]) dp[s] = 1;
        assert(subset_sum(r, n, target) == dp[target]);
    }
    printf("p19 OK\n");
    return 0;
}
