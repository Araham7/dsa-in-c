/* Problem 06: n ka sum banane wale sabse kam perfect squares.   12 -> 3 (4+4+4);  13 -> 2 (4+9)
 * Coins 1, 4, 9, 16, ... ke saath unbounded "coin change":
 *   dp[n] = 1 + squares s <= n par dp[n - s] ka min     O(n sqrt n)
 * Maths jaanch (Lagrange / Legendre): jawab hamesha <= 4 hota hai; yeh exact 4 tab hai jab
 * n = 4^a (8b + 7). Hum har n <= 20000 ke liye DP ko us theorem se verify karte hain.
 */
#include <stdio.h>
#include <math.h>
#include <assert.h>

int squares(int n, int *dp)
{
    dp[0] = 0;
    for (int i = 1; i <= n; i++) {
        dp[i] = i;                                     /* sab 1s */
        for (int s = 1; s * s <= i; s++) if (dp[i - s * s] + 1 < dp[i]) dp[i] = dp[i - s * s] + 1;
    }
    return dp[n];
}

static int theorem(int n)
{
    int r = (int)sqrt((double)n);
    if (r * r == n) return 1;
    for (int a = 1; a * a <= n; a++) { int b = (int)sqrt((double)(n - a * a)); for (int t = b - 1; t <= b + 1; t++) if (t >= 0 && t * t == n - a * a) return 2; }
    int m = n;
    while (m % 4 == 0) m /= 4;
    return m % 8 == 7 ? 4 : 3;
}

int main(void)
{
    static int dp[20001];
    squares(20000, dp);
    assert(dp[12] == 3 && dp[13] == 2);
    for (int n = 1; n <= 20000; n++) assert(dp[n] == theorem(n));
    printf("p06 OK\n");
    return 0;
}
