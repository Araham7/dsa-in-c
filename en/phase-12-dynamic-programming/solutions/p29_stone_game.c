/* Problem 29: Two players alternately take a pile from EITHER END of a row of piles;
 *             both play OPTIMALLY. By how much does the first player win (his total
 *             minus the opponent's)?
 * dp[i][j] = best (my total - your total) for the piles i..j when it's MY turn
 *          = max( a[i] - dp[i+1][j],  a[j] - dp[i][j-1] )
 * ("after I take, you face the rest and get dp of it - so subtract it").
 * This "score difference" trick turns a two-player game into a simple interval DP.
 * Checked against full minimax recursion.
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

static long long minimax(const int *a, int i, int j, int me, long long my, long long you)   /* returns final my - you */
{
    if (i > j) return my - you;
    long long x, y;
    if (me) {
        x = minimax(a, i + 1, j, 0, my + a[i], you);
        y = minimax(a, i, j - 1, 0, my + a[j], you);
        return x > y ? x : y;                          /* I maximise */
    }
    x = minimax(a, i + 1, j, 1, my, you + a[i]);
    y = minimax(a, i, j - 1, 1, my, you + a[j]);
    return x < y ? x : y;                              /* opponent minimises my lead */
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
