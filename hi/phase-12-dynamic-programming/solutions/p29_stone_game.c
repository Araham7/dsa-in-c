/* प्रश्न 29: दो players बारी-बारी piles की row के किसी भी END से एक pile लेते हैं;
 *             दोनों OPTIMALLY खेलते हैं। पहला player कितने से जीतता है (उसका total
 *             घटा opponent का)?
 * dp[i][j] = piles i..j के लिए best (मेरा total - आपका total) जब मेरी बारी हो
 *          = max( a[i] - dp[i+1][j],  a[j] - dp[i][j-1] )
 * ("मेरे लेने के बाद, आप बाकी का सामना करते हैं और उसका dp पाते हैं - इसलिए उसे घटाएँ")।
 * यह "score difference" trick दो-player game को सादे interval DP में बदल देता है।
 * पूरे minimax recursion से जाँचा गया।
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

long long game(const int *a, int n)
{
    long long dp[64][64];
    for (int i = n - 1; i >= 0; i--) {
        dp[i][i] = a[i];
        for (int j = i + 1; j < n; j++) {
            long long left = a[i] - dp[i + 1][j], right = a[j] - dp[i][j - 1];
            dp[i][j] = left > right ? left : right;
        }
    }
    return n ? dp[0][n - 1] : 0;
}

static long long minimax(const int *a, int i, int j, int me, long long my, long long you)   /* final मेरा - आपका लौटाता है */
{
    if (i > j) return my - you;
    long long x, y;
    if (me) {
        x = minimax(a, i + 1, j, 0, my + a[i], you);
        y = minimax(a, i, j - 1, 0, my + a[j], you);
        return x > y ? x : y;                          /* मैं maximise करता हूँ */
    }
    x = minimax(a, i + 1, j, 1, my, you + a[i]);
    y = minimax(a, i, j - 1, 1, my, you + a[j]);
    return x < y ? x : y;                              /* opponent मेरी बढ़त minimise करता है */
}

int main(void)
{
    int a[] = {5, 3, 4, 5};
    assert(game(a, 4) == 1);
    int x[16];
    for (int it = 0; it < 2000; it++) {
        int n = rnd(1, 13);
        for (int i = 0; i < n; i++) x[i] = rnd(1, 20);
        assert(game(x, n) == minimax(x, 0, n - 1, 1, 0, 0));
    }
    printf("p29 OK\n");
    return 0;
}
