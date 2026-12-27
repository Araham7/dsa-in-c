/* Problem 10: 2 x n board ko 1 x 2 dominoes se dhakne ke tareekon ki sankhya.
 *   Sabse baaye column ko dekho:
 *     ek KHADA domino use dhakta hai            -> T(n - 1)
 *     do LETE dominoes cols 1-2 dhakte hain     -> T(n - 2)
 *   T(n) = T(n-1) + T(n-2), T(0) = 1, T(1) = 1   (phir se Fibonacci!)
 * Chhote n ke liye brute-force cell-dar-cell tiler se verify kiya.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

static long long memo[92];
long long tilings(int n)
{
    if (n <= 1) return 1;
    if (memo[n]) return memo[n];
    return memo[n] = tilings(n - 1) + tilings(n - 2);
}

/* brute force: 2 x n grid ka pehla khaali cell har sambhav tareeke se bharo */
static int grid[2][20], W;
long long brute(void)
{
    int r = -1, c = -1;
    for (int j = 0; j < W && r < 0; j++) for (int i = 0; i < 2; i++) if (!grid[i][j]) { r = i; c = j; break; }
    if (r < 0) return 1;                                    /* poora dhaka hua */
    long long total = 0;
    if (r == 0 && !grid[1][c]) {                            /* khada domino */
        grid[0][c] = grid[1][c] = 1; total += brute(); grid[0][c] = grid[1][c] = 0;
    }
    if (c + 1 < W && !grid[r][c + 1]) {                     /* leta domino */
        grid[r][c] = grid[r][c + 1] = 1; total += brute(); grid[r][c] = grid[r][c + 1] = 0;
    }
    return total;
}

int main(void)
{
    for (W = 0; W <= 16; W++) { memset(grid, 0, sizeof grid); assert(brute() == tilings(W)); }
    printf("2 x 50 board: %lld tilings\np10 OK\n", tilings(50));
    return 0;
}
