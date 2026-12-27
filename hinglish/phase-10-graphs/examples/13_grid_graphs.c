/* Example 13: GRIDS bhi graphs hain (implicit graphs - edge list ki zaroorat nahi).
 *
 * Har cell (r, c) ek vertex hai; uske padosi 4 (ya 8) paas ke cells hain.
 * Direction arrays dr[] / dc[] adjacency list ki jagah lete hain.
 *   - flood fill / islands gino      : har unvisited land cell se DFS ya BFS
 *   - maze mein shortest path          : start se BFS
 *   - SABSE PAAS ke exit se doori   : MULTI-SOURCE BFS - saare exits time 0 par queue mein
 * Asli zindagi: MS Paint ka paint-bucket tool (flood fill); robot vacuum ka naksha;
 * "har ghar sabse paas ke fire station se kitni door hai".
 * Cell ko id = r * C + c ki tarah encode karne se 1-D arrays dobara use ho sakte hain (dist[id], ids ki queue).
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "../solutions/rnd.h"

#define R 6
#define C 8
static const int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};

static void fill(char g[R][C + 1], int r, int c, char from, char to)   /* recursive flood fill */
{
    if (r < 0 || c < 0 || r >= R || c >= C || g[r][c] != from) return;
    g[r][c] = to;
    for (int k = 0; k < 4; k++) fill(g, r + dr[k], c + dc[k], from, to);
}

int count_islands(char g[R][C + 1])
{
    char t[R][C + 1];
    memcpy(t, g, sizeof t);
    int n = 0;
    for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) if (t[r][c] == '#') { n++; fill(t, r, c, '#', '.'); }
    return n;
}

/* multi-source BFS: har cell se sabse paas ke 'E' tak doori (deewarein 'X' rokti hain) */
void nearest_exit(char g[R][C + 1], int dist[R][C])
{
    int q[R * C], head = 0, tail = 0;
    for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) {
        dist[r][c] = -1;
        if (g[r][c] == 'E') { dist[r][c] = 0; q[tail++] = r * C + c; }   /* SAARE sources ek saath shuru */
    }
    while (head < tail) {
        int id = q[head++], r = id / C, c = id % C;
        for (int k = 0; k < 4; k++) {
            int nr = r + dr[k], nc = c + dc[k];
            if (nr < 0 || nc < 0 || nr >= R || nc >= C || g[nr][nc] == 'X' || dist[nr][nc] != -1) continue;
            dist[nr][nc] = dist[r][c] + 1;
            q[tail++] = nr * C + nc;
        }
    }
}

int main(void)
{
    char sea[R][C + 1] = {"##..#...", "#...##..", "...#....", "..###..#", "......##", "#......."};
    printf("islands: %d\n", count_islands(sea));
    assert(count_islands(sea) == 5);

    char map[R][C + 1] = {"E....X..", ".XX..X..", "....XX..", ".X......", ".X..XXX.", ".......E"};
    int d[R][C];
    nearest_exit(map, d);
    printf("steps to the nearest exit (X = wall):\n");
    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) { if (map[r][c] == 'X') printf("  X"); else printf("%3d", d[r][c]); }
        printf("\n");
    }
    /* har cell ko har exit se alag BFS ke khilaaf check karo */
    for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) {
        if (map[r][c] == 'X') continue;
        int best = -1;
        for (int er = 0; er < R; er++) for (int ec = 0; ec < C; ec++) {
            if (map[er][ec] != 'E') continue;
            int dd[R][C], q[R * C], h = 0, t = 0;
            for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) dd[i][j] = -1;
            dd[er][ec] = 0; q[t++] = er * C + ec;
            while (h < t) { int id = q[h++], a = id / C, b = id % C; for (int k = 0; k < 4; k++) { int x = a + dr[k], y = b + dc[k]; if (x >= 0 && y >= 0 && x < R && y < C && map[x][y] != 'X' && dd[x][y] < 0) { dd[x][y] = dd[a][b] + 1; q[t++] = x * C + y; } } }
            if (dd[r][c] >= 0 && (best < 0 || dd[r][c] < best)) best = dd[r][c];
        }
        assert(d[r][c] == best);
    }
    printf("grid graphs OK\n");
    return 0;
}
