/*
 * 16_rat_in_maze.c
 * ----------------
 * Topic : GRID par backtracking. Bhoolbhulaiya ke upar-baayein se
 *         neeche-daayein tak har raasta dhoondho, khule cells (1) se Down, Left, Right, Up chalte hue,
 *         ek raaste mein kisi cell ko do baar na dekhte hue.
 *
 *   cell ko visited mark karo  ->  4 dishaayein try karo  ->  unmark (backtrack)
 * Unmark karna zaroori hai: ek raaste ka use kiya cell kisi aur raaste ko chahiye ho sakta hai.
 */

#include <stdio.h>
#include <string.h>
#include <assert.h>

#define N 4
static int maze[N][N] = {
    {1, 0, 0, 0},
    {1, 1, 0, 1},
    {1, 1, 0, 0},
    {0, 1, 1, 1},
};
static int visited[N][N];
static char path[N * N + 1];
static int paths;

static const int dr[] = {1, 0, 0, -1};
static const int dc[] = {0, -1, 1, 0};
static const char dname[] = {'D', 'L', 'R', 'U'};   /* lexicographic kram */

void explore(int r, int c, int len)
{
    if (r == N - 1 && c == N - 1) {                  /* exit par pahunch gaye */
        path[len] = '\0';
        printf("  %s\n", path);
        paths++;
        return;
    }
    visited[r][c] = 1;                               /* chuno */
    for (int d = 0; d < 4; d++) {
        int nr = r + dr[d], nc = c + dc[d];
        if (nr < 0 || nr >= N || nc < 0 || nc >= N) continue;   /* grid se bahar */
        if (!maze[nr][nc] || visited[nr][nc]) continue;          /* deewar ya loop */
        path[len] = dname[d];
        explore(nr, nc, len + 1);                    /* explore */
    }
    visited[r][c] = 0;                               /* un-choose */
}

int main(void)
{
    printf("paths:\n");
    explore(0, 0, 0);
    assert(paths == 2);                              /* DDRDRR aur DRDDRR */
    return 0;
}
