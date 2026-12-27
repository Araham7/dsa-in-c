/* Problem 09: Ek baar mein 1, 2 ya 3 kadam lekar n seedhiyan chadho. Kitne tareeke?
 *   ways(n) = ways(n-1) + ways(n-2) + ways(n-3), ways(0) = 1, ways(<0) = 0
 * Saadhaaran recursion: exponential. Memoized: O(n). Bottom-up loop se compare kiya.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

static long long memo[80];

long long ways(int n)
{
    if (n < 0) return 0;
    if (n == 0) return 1;
    if (memo[n] != -1) return memo[n];
    return memo[n] = ways(n - 1) + ways(n - 2) + ways(n - 3);
}

int main(void)
{
    memset(memo, -1, sizeof memo);
    long long dp[80] = {1};
    for (int i = 1; i < 70; i++) dp[i] = dp[i - 1] + (i >= 2 ? dp[i - 2] : 0) + (i >= 3 ? dp[i - 3] : 0);
    for (int n = 0; n < 70; n++) assert(ways(n) == dp[n]);
    assert(ways(4) == 7);         /* 1111 112 121 211 22 13 31 */
    printf("ways(50) = %lld\np09 OK\n", ways(50));
    return 0;
}
