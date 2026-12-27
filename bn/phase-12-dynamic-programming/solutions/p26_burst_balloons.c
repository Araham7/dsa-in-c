/* সমস্যা 26: Burst balloons। বেলুন i ফাটালে left * nums[i] * right পাওয়া যায়, যেখানে
 *             left/right তার বর্তমান প্রতিবেশী (প্রান্তের বাইরে 1)। সর্বোচ্চ coin?
 *   [3, 1, 5, 8] -> 167
 * "প্রথমে কোন বেলুন?" ভাবলে সমস্যা ভেঙে যায় (প্রতিবেশী বদলায়)। ভাবো
 * "open interval (i, j)-তে শেষে কোন বেলুন": যখন k শেষে ফাটে, তার
 * প্রতিবেশী ঠিক সীমানা i আর j, আর (i, k), (k, j) স্বাধীন।
 *   dp[i][j] = i < k < j-এর ওপর dp[i][k] + dp[k][j] + v[i] * v[k] * v[j]-এর max
 * যেখানে v = [1, nums..., 1]।  Interval DP, O(n^3)।
 * সব burst ক্রমে brute force দিয়ে যাচাই।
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
