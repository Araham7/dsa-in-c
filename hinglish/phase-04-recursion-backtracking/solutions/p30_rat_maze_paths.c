/* Problem 30: Rat in a maze - (0,0) se (n-1,n-1) tak SAARE raaste list karo
 *             D, L, R, U chaalon se, har raaste mein har cell zyada se zyada ek baar, output sorted.
 * Dishaayein alphabetical kram (D, L, R, U) mein try karne se raaste
 * pehle se sorted milte hain. Random mazes par alag counting DFS se ginti cross-check ki.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "common_rand.h"

#define MX 6
static int n, maze[MX][MX], vis[MX][MX];
static char path[MX * MX + 1], last[MX * MX + 1];
static int count;
static const int dr[] = {1, 0, 0, -1}, dc[] = {0, -1, 1, 0};
static const char dn[] = "DLRU";

void go(int r, int c, int len)
{
    if (r == n - 1 && c == n - 1) {
        path[len] = '\0';
        if (count) assert(strcmp(last, path) < 0);   /* sorted kram */
        strcpy(last, path);
        count++;
        return;
    }
    vis[r][c] = 1;
    for (int d = 0; d < 4; d++) {
        int nr = r + dr[d], nc = c + dc[d];
        if (nr < 0 || nc < 0 || nr >= n || nc >= n || !maze[nr][nc] || vis[nr][nc]) continue;
        path[len] = dn[d];
        go(nr, nc, len + 1);
    }
    vis[r][c] = 0;
}

int count_paths(int r, int c)                       /* swatantra counter */
{
    if (r == n - 1 && c == n - 1) return 1;
    vis[r][c] = 1;
    int total = 0;
    for (int d = 3; d >= 0; d--) {                   /* jaan-boojhkar alag kram */
        int nr = r + dr[d], nc = c + dc[d];
        if (nr >= 0 && nc >= 0 && nr < n && nc < n && maze[nr][nc] && !vis[nr][nc]) total += count_paths(nr, nc);
    }
    vis[r][c] = 0;
    return total;
}

int main(void)
{
    int m[4][4] = { {1, 0, 0, 0}, {1, 1, 0, 1}, {1, 1, 0, 0}, {0, 1, 1, 1} };
    n = 4;
    for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) maze[i][j] = m[i][j];   /* row sizes alag hain: cell dar cell copy */
    count = 0; go(0, 0, 0);
    assert(count == 2);
    for (int t = 0; t < 300; t++) {
        n = rnd_range(2, 5);
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) maze[i][j] = rnd_range(0, 3) != 0;
        maze[0][0] = maze[n - 1][n - 1] = 1;
        count = 0; go(0, 0, 0);
        assert(count == count_paths(0, 0));
    }
    printf("p30 OK\n");
    return 0;
}
