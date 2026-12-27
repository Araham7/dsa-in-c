/* Problem 01: House robber. Houses in a row with money a[i]; you can't rob two
 *             ADJACENT houses. Maximum loot?   (II) The houses are in a CIRCLE.
 * I : dp[i] = max(dp[i-1], dp[i-2] + a[i])   - two variables are enough
 * II: the first and last houses are neighbours, so solve I twice:
 *     without the last house, and without the first house; take the better.
 * Checked against brute force over all non-adjacent subsets.
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

long long rob_line(const int *a, int lo, int hi)       /* houses lo..hi inclusive */
{
    long long prev2 = 0, prev1 = 0;                    /* best up to i-2, up to i-1 */
    for (int i = lo; i <= hi; i++) {
        long long cur = prev1 > prev2 + a[i] ? prev1 : prev2 + a[i];
        prev2 = prev1; prev1 = cur;
    }
    return prev1;
}

long long rob_circle(const int *a, int n)
{
    if (n == 1) return a[0];
    long long x = rob_line(a, 0, n - 2), y = rob_line(a, 1, n - 1);
    return x > y ? x : y;
}

int main(void)
{
    int a[] = {2, 7, 9, 3, 1}, b[] = {2, 3, 2};
    assert(rob_line(a, 0, 4) == 12 && rob_circle(b, 3) == 3);
    int x[18];
    for (int it = 0; it < 3000; it++) {
        int n = rnd(1, 16);
        for (int i = 0; i < n; i++) x[i] = rnd(0, 50);
        long long bl = 0, bc = 0;
        for (int mask = 0; mask < (1 << n); mask++) {
            if (mask & (mask >> 1)) continue;          /* two adjacent bits set */
            long long s = 0;
            for (int i = 0; i < n; i++) if (mask >> i & 1) s += x[i];
            if (s > bl) bl = s;
            if (!(n > 1 && (mask & 1) && (mask >> (n - 1) & 1)) && s > bc) bc = s;   /* first and last not both */
        }
        assert(rob_line(x, 0, n - 1) == bl && rob_circle(x, n) == bc);
    }
    printf("p01 OK\n");
    return 0;
}
