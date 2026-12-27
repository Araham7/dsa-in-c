/* Problem 35: Sadte santre. Grid: 0 khaali, 1 taaza, 2 sada. Har minute,
 *             sade santre apne 4 padosiyon ko sada dete hain. Koi taaza santra na
 *             bache tab tak ke minute, ya asambhav ho to -1.
 * MULTI-SOURCE BFS: time 0 par SAARE sade santre queue mein daalo. Har taaze santre
 * ka BFS level = woh minute jab woh sadta hai. Jawab = max level.
 * Minute-dar-minute simulation se jaancha gaya.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

#define M 12
int rot_time(int R, int C, int g[M][M])
{
    int d[M][M], qr[M * M], qc[M * M], h = 0, t = 0, fresh = 0, best = 0;
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) {
        d[i][j] = -1;
        if (g[i][j] == 2) { d[i][j] = 0; qr[t] = i; qc[t++] = j; }
        if (g[i][j] == 1) fresh++;
    }
    static const int dr[] = {1, -1, 0, 0}, dc[] = {0, 0, 1, -1};
    while (h < t) {
        int r = qr[h], c = qc[h++];
        for (int k = 0; k < 4; k++) {
            int nr = r + dr[k], nc = c + dc[k];
            if (nr < 0 || nc < 0 || nr >= R || nc >= C || g[nr][nc] != 1 || d[nr][nc] != -1) continue;
            d[nr][nc] = d[r][c] + 1;
            if (d[nr][nc] > best) best = d[nr][nc];
            fresh--;
            qr[t] = nr; qc[t++] = nc;
        }
    }
    return fresh ? -1 : best;
}

static int simulate(int R, int C, int g0[M][M])
{
    int g[M][M], n[M][M];
    memcpy(g, g0, sizeof g);
    for (int minute = 0; ; minute++) {
        int fresh = 0, changed = 0;
        memcpy(n, g, sizeof g);
        for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) if (g[i][j] == 1) {
            fresh++;
            if ((i > 0 && g[i - 1][j] == 2) || (i + 1 < R && g[i + 1][j] == 2) || (j > 0 && g[i][j - 1] == 2) || (j + 1 < C && g[i][j + 1] == 2)) { n[i][j] = 2; changed = 1; }
        }
        if (!fresh) return minute;
        if (!changed) return -1;
        memcpy(g, n, sizeof g);
    }
}

int main(void)
{
    int g[M][M] = {{2, 1, 1}, {1, 1, 0}, {0, 1, 1}};
    assert(rot_time(3, 3, g) == 4);
    for (int t = 0; t < 500; t++) {
        int R = rnd(1, M), C = rnd(1, M);
        int h[M][M] = {{0}};
        for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) { int x = rnd(0, 9); h[i][j] = x < 2 ? 0 : x < 9 ? 1 : 2; }
        assert(rot_time(R, C, h) == simulate(R, C, h));
    }
    printf("p35 OK\n");
    return 0;
}
