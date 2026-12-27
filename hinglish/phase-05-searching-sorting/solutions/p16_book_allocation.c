/* Problem 16: Book allocation / split array largest sum. Array ko m
 *             LAGAATAR hisson mein todo, sabse bade hisse ka jod minimum karte hue.
 *   [7,2,5,10,8], m = 2 -> 18  ([7,2,5] [10,8])
 * test(limit): har jod <= limit wale greedy hisson ki sankhya; parts <= m ?
 * DP se verify kiya: best[i][p] = j par min of max(best[j][p-1], sum(j..i)).
 */
#include <stdio.h>
#include <limits.h>
#include <assert.h>
#include "sort_check.h"

static int parts_needed(const int *a, int n, long long limit)
{
    int parts = 1;
    long long s = 0;
    for (int i = 0; i < n; i++) {
        if (s + a[i] > limit) { parts++; s = 0; }
        s += a[i];
    }
    return parts;
}

long long split(const int *a, int n, int m)
{
    long long lo = 0, hi = 0;
    for (int i = 0; i < n; i++) { if (a[i] > lo) lo = a[i]; hi += a[i]; }
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (parts_needed(a, n, mid) <= m) hi = mid; else lo = mid + 1;
    }
    return lo;
}

int main(void)
{
    int a[] = {7, 2, 5, 10, 8};
    assert(split(a, 5, 2) == 18);
    int r[30];
    for (int t = 0; t < 300; t++) {
        int n = sc_rand(1, 30), m = sc_rand(1, n);
        long long pre[31] = {0}, dp[31][31];
        for (int i = 0; i < n; i++) { r[i] = sc_rand(0, 50); pre[i + 1] = pre[i] + r[i]; }
        for (int i = 0; i <= n; i++) for (int p = 0; p <= m; p++) dp[i][p] = LLONG_MAX;
        dp[0][0] = 0;
        for (int i = 1; i <= n; i++)
            for (int p = 1; p <= m; p++)
                for (int j = 0; j < i; j++) {
                    if (dp[j][p - 1] == LLONG_MAX) continue;
                    long long v = dp[j][p - 1] > pre[i] - pre[j] ? dp[j][p - 1] : pre[i] - pre[j];
                    if (v < dp[i][p]) dp[i][p] = v;
                }
        long long best = LLONG_MAX;
        for (int p = 1; p <= m; p++) if (dp[n][p] < best) best = dp[n][p];   /* kam hisse bhi allowed */
        assert(split(r, n, m) == best);
    }
    printf("p16 OK\n");
    return 0;
}
