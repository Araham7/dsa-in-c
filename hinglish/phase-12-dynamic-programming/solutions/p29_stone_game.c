/* Problem 29: Do players baari-baari piles ki row ke KISI BHI END se ek pile lete hain;
 *             dono OPTIMALLY khelte hain. Pehla player kitne se jeet-ta hai (uska total
 *             minus opponent ka)?
 * dp[i][j] = piles i..j ke liye best (mera total - tumhara total) jab MERI baari ho
 *          = max( a[i] - dp[i+1][j],  a[j] - dp[i][j-1] )
 * ("mere lene ke baad, tum baaki ka saamna karte ho aur uska dp paate ho - isliye use ghatao").
 * Yeh "score difference" trick do-player game ko saade interval DP mein badal deta hai.
 * Poore minimax recursion se jaancha gaya.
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

static long long minimax(const int *a, int i, int j, int me, long long my, long long you)   /* final mera - tumhara return karta hai */
{
    if (i > j) return my - you;
    long long x, y;
    if (me) {
        x = minimax(a, i + 1, j, 0, my + a[i], you);
        y = minimax(a, i, j - 1, 0, my + a[j], you);
        return x > y ? x : y;                          /* main maximise karta hoon */
    }
    x = minimax(a, i + 1, j, 1, my, you + a[i]);
    y = minimax(a, i, j - 1, 1, my, you + a[j]);
    return x < y ? x : y;                              /* opponent meri badhat minimise karta hai */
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
