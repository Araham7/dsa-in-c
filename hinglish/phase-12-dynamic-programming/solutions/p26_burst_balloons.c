/* Problem 26: Burst balloons. Balloon i phodne se left * nums[i] * right milta hai, jahan
 *             left/right uske CURRENT padosi hain (ends ke paar 1). Max coins?
 *   [3, 1, 5, 8] -> 167
 * "Pehle kaun sa balloon?" sochna problem tod deta hai (padosi badalte hain). Socho
 * "open interval (i, j) mein AAKHRI kaun sa balloon": jab k aakhir mein phoota, uske
 * padosi bilkul boundaries i aur j hain, aur (i, k), (k, j) independent hain.
 *   dp[i][j] = i < k < j par dp[i][k] + dp[k][j] + v[i] * v[k] * v[j] ka max
 * jahan v = [1, nums..., 1].  Interval DP, O(n^3).
 * Saare burst orders par brute force se jaancha gaya.
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

int max_coins(const int *nums, int n)
{
    int v[64], dp[64][64] = {{0}};
    v[0] = v[n + 1] = 1;
    for (int i = 0; i < n; i++) v[i + 1] = nums[i];
    for (int len = 2; len <= n + 1; len++)              /* j - i */
        for (int i = 0; i + len <= n + 1; i++) {
            int j = i + len;
            for (int k = i + 1; k < j; k++) {
                int c = dp[i][k] + dp[k][j] + v[i] * v[k] * v[j];
                if (c > dp[i][j]) dp[i][j] = c;
            }
        }
    return dp[0][n + 1];
}

static int brute(int *a, int n)
{
    if (!n) return 0;
    int best = 0;
    for (int i = 0; i < n; i++) {
        int l = i ? a[i - 1] : 1, r = i + 1 < n ? a[i + 1] : 1, b[10], m = 0;
        for (int k = 0; k < n; k++) if (k != i) b[m++] = a[k];
        int c = l * a[i] * r + brute(b, m);
        if (c > best) best = c;
    }
    return best;
}

int main(void)
{
    int a[] = {3, 1, 5, 8};
    assert(max_coins(a, 4) == 167);
    int x[10], y[10];
    for (int it = 0; it < 500; it++) {
        int n = rnd(0, 7);
        for (int i = 0; i < n; i++) x[i] = y[i] = rnd(0, 9);
        assert(max_coins(x, n) == brute(y, n));
    }
    printf("p26 OK\n");
    return 0;
}
