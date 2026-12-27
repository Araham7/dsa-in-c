/* Problem 37: Ways to tile a 2 x n board with dominoes (2x1, any rotation) and
 *             L-shaped trominoes (any rotation), mod 1e9+7.   n = 3 -> 5
 * PROFILE DP: process the board column by column; the state is which cells of the
 * NEXT column are already filled by pieces sticking out (00, 01, 10, 11 as bits).
 *   f[n] = fully filled up to column n, g[n] = filled up to n plus ONE extra cell
 *   f[n] = f[n-1] + f[n-2] + 2 g[n-2]
 *   g[n] = g[n-1] + f[n-1]
 * Closed form check: f[n] = 2 f[n-1] + f[n-3].
 * Checked against brute-force tiling search for n <= 10.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

#define MOD 1000000007LL

long long tilings(int n)
{
    long long f[1001], g[1001];
    f[0] = 1; f[1] = 1; g[0] = 0; g[1] = 1;            /* g[1]: column 1 filled plus one cell of column 2 */
    for (int i = 2; i <= n; i++) {
        f[i] = (f[i - 1] + f[i - 2] + 2 * g[i - 2]) % MOD;
        g[i] = (g[i - 1] + f[i - 1]) % MOD;
    }
    return f[n];
}

/* brute force: fill the first empty cell (column-major) with every piece that fits */
static int N;
static char board[2][16];
static long long fill(void)
{
    int r = -1, c = -1;
    for (int cc = 0; cc < N && r < 0; cc++) for (int rr = 0; rr < 2; rr++) if (!board[rr][cc]) { r = rr; c = cc; break; }
    if (r < 0) return 1;
    /* all piece shapes as cell offsets, anchored at their first cell in column-major order */
    static const int shapes[][3][2] = {
        {{0, 0}, {1, 0}, {9, 9}}, {{0, 0}, {0, 1}, {9, 9}},                         /* dominoes: vertical, horizontal */
        {{0, 0}, {1, 0}, {0, 1}}, {{0, 0}, {1, 0}, {1, 1}}, {{0, 0}, {0, 1}, {1, 1}}, {{0, 0}, {-1, 1}, {0, 1}}  /* the 4 L-trominoes */
    };
    long long total = 0;
    for (int s = 0; s < 6; s++) {
        int ok = 1, cells[3][2], k = 0;
        for (int i = 0; i < 3; i++) {
            if (shapes[s][i][0] == 9) continue;
            int rr = r + shapes[s][i][0], cc = c + shapes[s][i][1];
            if (rr < 0 || rr > 1 || cc < 0 || cc >= N || board[rr][cc]) { ok = 0; break; }
            cells[k][0] = rr; cells[k][1] = cc; k++;
        }
        if (!ok) continue;
        for (int i = 0; i < k; i++) board[cells[i][0]][cells[i][1]] = 1;
        total += fill();
        for (int i = 0; i < k; i++) board[cells[i][0]][cells[i][1]] = 0;
    }
    return total;
}

int main(void)
{
    assert(tilings(1) == 1 && tilings(2) == 2 && tilings(3) == 5);
    for (N = 1; N <= 10; N++) { memset(board, 0, sizeof board); assert(tilings(N) == fill()); }
    for (int n = 3; n <= 1000; n++) assert(tilings(n) == (2 * tilings(n - 1) + tilings(n - 3)) % MOD);
    printf("2 x 1000 board: %lld tilings (mod 1e9+7)\n", tilings(1000));
    printf("p37 OK\n");
    return 0;
}
