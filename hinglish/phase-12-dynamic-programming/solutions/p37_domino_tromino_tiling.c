/* Problem 37: 2 x n board ko dominoes (2x1, koi bhi rotation) aur
 *             L-shaped trominoes (koi bhi rotation) se tile karne ke tareeke, mod 1e9+7.   n = 3 -> 5
 * PROFILE DP: board ko column dar column process karo; state yeh hai ki AGLE column ki
 * kaun si cells bahar nikle pieces se pehle hi bhari hain (00, 01, 10, 11 bits ki tarah).
 *   f[n] = column n tak poora bhara, g[n] = n tak bhara plus EK extra cell
 *   f[n] = f[n-1] + f[n-2] + 2 g[n-2]
 *   g[n] = g[n-1] + f[n-1]
 * Closed form jaanch: f[n] = 2 f[n-1] + f[n-3].
 * n <= 10 ke liye brute-force tiling search se jaancha gaya.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

#define MOD 1000000007LL

long long tilings(int n)
{
    long long f[1001], g[1001];
    f[0] = 1; f[1] = 1; g[0] = 0; g[1] = 1;            /* g[1]: column 1 bhara plus column 2 ki ek cell */
    for (int i = 2; i <= n; i++) {
        f[i] = (f[i - 1] + f[i - 2] + 2 * g[i - 2]) % MOD;
        g[i] = (g[i - 1] + f[i - 1]) % MOD;
    }
    return f[n];
}

/* brute force: pehli khaali cell (column-major) ko har fit hone wale piece se bharo */
static int N;
static char board[2][16];
static long long fill(void)
{
    int r = -1, c = -1;
    for (int cc = 0; cc < N && r < 0; cc++) for (int rr = 0; rr < 2; rr++) if (!board[rr][cc]) { r = rr; c = cc; break; }
    if (r < 0) return 1;
    /* saare piece shapes cell offsets ki tarah, column-major kram mein unki pehli cell par anchored */
    static const int shapes[][3][2] = {
        {{0, 0}, {1, 0}, {9, 9}}, {{0, 0}, {0, 1}, {9, 9}},                         /* dominoes: vertical, horizontal */
        {{0, 0}, {1, 0}, {0, 1}}, {{0, 0}, {1, 0}, {1, 1}}, {{0, 0}, {0, 1}, {1, 1}}, {{0, 0}, {-1, 1}, {0, 1}}  /* 4 L-trominoes */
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
