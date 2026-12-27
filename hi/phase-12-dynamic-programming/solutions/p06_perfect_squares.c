/* प्रश्न 06: n का sum बनाने वाले सबसे कम perfect squares।   12 -> 3 (4+4+4);  13 -> 2 (4+9)
 * Coins 1, 4, 9, 16, ... के साथ unbounded "coin change":
 *   dp[n] = 1 + squares s <= n पर dp[n - s] का min     O(n sqrt n)
 * Maths जाँच (Lagrange / Legendre): उत्तर हमेशा <= 4 होता है; यह ठीक 4 तब है जब
 * n = 4^a (8b + 7)। हम हर n <= 20000 के लिए DP को उस theorem से verify करते हैं।
 */
#include <stdio.h>
#include <math.h>
#include <assert.h>

int squares(int n, int *dp)
{
    dp[0] = 0;
    for (int i = 1; i <= n; i++) {
        dp[i] = i;                                     /* सब 1s */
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
