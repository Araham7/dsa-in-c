/* Problem 04: Frog jump with cost. Stones with heights h[i]; the frog jumps from i to
 *             any of i+1 .. i+k, paying |h[i] - h[j]|. Minimum cost from stone 0 to n-1.
 *             (k = 2 is "min cost climbing stairs" style.)
 * dp[j] = min over i in [j-k, j-1] of dp[i] + |h[i] - h[j]|    O(n k)
 * Checked against brute force over all jump sequences.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

long long frog(const int *h, int n, int k)
{
    long long dp[2000];
    dp[0] = 0;
    for (int j = 1; j < n; j++) {
        dp[j] = -1;
        for (int i = j - 1; i >= 0 && i >= j - k; i--) {
            long long c = dp[i] + abs(h[i] - h[j]);
            if (dp[j] < 0 || c < dp[j]) dp[j] = c;
        }
    }
    return dp[n - 1];
}

static long long brute(const int *h, int n, int k, int at)
{
    if (at == n - 1) return 0;
    long long best = -1;
    for (int j = at + 1; j <= at + k && j < n; j++) { long long c = abs(h[at] - h[j]) + brute(h, n, k, j); if (best < 0 || c < best) best = c; }
    return best;
}

int main(void)
{
    int a[] = {10, 30, 40, 20}, b[] = {10, 30, 40, 50, 20};
    assert(frog(a, 4, 2) == 30 && frog(b, 5, 3) == 30);
    int h[20];
    for (int it = 0; it < 3000; it++) {
        int n = rnd(1, 15), k = rnd(1, 4);
        for (int i = 0; i < n; i++) h[i] = rnd(0, 40);
        assert(frog(h, n, k) == brute(h, n, k, 0));
    }
    printf("p04 OK\n");
    return 0;
}
