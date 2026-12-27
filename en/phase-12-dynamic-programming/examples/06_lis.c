/* Example 06: LONGEST INCREASING SUBSEQUENCE (strictly increasing, not contiguous).
 *   [10, 9, 2, 5, 3, 7, 101, 18] -> 4   (2, 3, 7, 18)
 * (a) O(n^2) DP: dp[i] = length of the LIS ENDING at i
 *                dp[i] = 1 + max(dp[j]) over j < i with a[j] < a[i]
 *     The answer is max(dp[i]) - not dp[n-1]! (the LIS can end anywhere)
 * (b) O(n log n) "PATIENCE SORTING": tails[k] = smallest possible LAST value of an
 *     increasing subsequence of length k+1. For each x, binary-search the first tail
 *     >= x and replace it (or append). len(tails) = the answer.
 *     tails is NOT itself an LIS - keep parent links to rebuild one.
 * Real life: the longest run of improving test scores; stacking boxes; the
 * "longest chain" in version histories.
 * Both checked against brute force over subsets; the rebuilt sequence is verified.
 */
#include <stdio.h>
#include <assert.h>
#include "../solutions/rnd.h"

int lis_n2(const int *a, int n)
{
    int dp[3000], best = 0;
    for (int i = 0; i < n; i++) {
        dp[i] = 1;
        for (int j = 0; j < i; j++) if (a[j] < a[i] && dp[j] + 1 > dp[i]) dp[i] = dp[j] + 1;
        if (dp[i] > best) best = dp[i];
    }
    return best;
}

int lis_nlogn(const int *a, int n, int *seq)           /* also writes one LIS into seq */
{
    int tails_idx[3000], parent[3000], len = 0;        /* store INDICES so we can rebuild */
    for (int i = 0; i < n; i++) {
        int lo = 0, hi = len;                          /* first tail with value >= a[i] */
        while (lo < hi) { int mid = (lo + hi) / 2; if (a[tails_idx[mid]] < a[i]) lo = mid + 1; else hi = mid; }
        parent[i] = lo ? tails_idx[lo - 1] : -1;
        tails_idx[lo] = i;
        if (lo == len) len++;
    }
    for (int k = len - 1, i = len ? tails_idx[len - 1] : -1; k >= 0; k--, i = parent[i]) seq[k] = a[i];
    return len;
}

int main(void)
{
    int a[] = {10, 9, 2, 5, 3, 7, 101, 18}, s[3000];
    assert(lis_n2(a, 8) == 4 && lis_nlogn(a, 8, s) == 4);
    int x[3000];
    for (int it = 0; it < 2000; it++) {
        int n = rnd(0, 14);
        for (int i = 0; i < n; i++) x[i] = rnd(0, 10);
        int best = 0;
        for (int mask = 0; mask < (1 << n); mask++) {
            int last = -1, ok = 1, cnt = 0;
            for (int i = 0; i < n && ok; i++) if (mask >> i & 1) { if (x[i] <= last) ok = 0; last = x[i]; cnt++; }
            if (ok && cnt > best) best = cnt;
        }
        int k = lis_nlogn(x, n, s);
        assert(lis_n2(x, n) == best && k == best);
        for (int i = 1; i < k; i++) assert(s[i - 1] < s[i]);   /* increasing ... */
        for (int i = 0, j = 0; i < k; i++) { while (j < n && x[j] != s[i]) j++; assert(j < n); j++; }   /* ... and a subsequence */
    }
    for (int i = 0; i < 3000; i++) x[i] = rnd(0, 100000);   /* bigger: the two methods agree */
    assert(lis_n2(x, 3000) == lis_nlogn(x, 3000, s));
    printf("LIS OK\n");
    return 0;
}
