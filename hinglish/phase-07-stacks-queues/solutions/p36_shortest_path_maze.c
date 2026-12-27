/* Problem 36: Binary maze (0 = khula, 1 = deewar) mein top-left se
 *             bottom-right tak shortest path, 8 dishaon mein chalte hue. Path par
 *             cells ki sankhya return karo, ya -1.
 * BFS unweighted graphs mein shortest paths deta hai: kisi cell tak pehli baar
 * sabse kam kadamon se pahunchte hain. Dheeme Bellman-Ford-style relaxation se jaancha gaya.
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

#define M 10
static const int dr[] = {-1, -1, -1, 0, 0, 1, 1, 1}, dc[] = {-1, 0, 1, -1, 1, -1, 0, 1};

int shortest(int n, int g[M][M])
{
    if (g[0][0] || g[n - 1][n - 1]) return -1;
    int d[M][M], qr[M * M], qc[M * M], h = 0, t = 0;
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) d[i][j] = -1;
    d[0][0] = 1; qr[t] = 0; qc[t++] = 0;
    while (h < t) {
        int r = qr[h], c = qc[h++];
        if (r == n - 1 && c == n - 1) return d[r][c];
        for (int k = 0; k < 8; k++) {
            int nr = r + dr[k], nc = c + dc[k];
            if (nr < 0 || nc < 0 || nr >= n || nc >= n || g[nr][nc] || d[nr][nc] != -1) continue;
            d[nr][nc] = d[r][c] + 1;
            qr[t] = nr; qc[t++] = nc;
        }
    }
    return -1;
}

static int slow(int n, int g[M][M])
{
    if (g[0][0] || g[n - 1][n - 1]) return -1;
    int d[M][M];
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) d[i][j] = 1 << 20;
    d[0][0] = 1;
    for (int changed = 1; changed; ) {                /* jab tak kuch behtar na ho relax karo */
        changed = 0;
        for (int r = 0; r < n; r++) for (int c = 0; c < n; c++) if (!g[r][c])
            for (int k = 0; k < 8; k++) {
                int nr = r + dr[k], nc = c + dc[k];
                if (nr < 0 || nc < 0 || nr >= n || nc >= n || g[nr][nc]) continue;
                if (d[r][c] + 1 < d[nr][nc]) { d[nr][nc] = d[r][c] + 1; changed = 1; }
            }
    }
    return d[n - 1][n - 1] >= 1 << 20 ? -1 : d[n - 1][n - 1];
}

int main(void)
{
    int g[M][M] = {{0, 0, 0}, {1, 1, 0}, {1, 1, 0}};
    assert(shortest(3, g) == 4);
    for (int t = 0; t < 500; t++) {
        int n = rnd(1, M), h[M][M];
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) h[i][j] = rnd(0, 2) == 0;
        assert(shortest(n, h) == slow(n, h));
    }
    printf("p36 OK\n");
    return 0;
}
