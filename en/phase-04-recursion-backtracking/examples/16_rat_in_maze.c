/*
 * 16_rat_in_maze.c
 * ----------------
 * Topic : Backtracking on a GRID. Find every path from the top-left to the
 *         bottom-right of a maze moving Down, Left, Right, Up through open cells (1),
 *         never visiting a cell twice in the same path.
 *
 *   mark the cell visited  ->  try 4 directions  ->  unmark (backtrack)
 * Unmarking is essential: a cell used by one path may be needed by another.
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
static const char dname[] = {'D', 'L', 'R', 'U'};   /* lexicographic order */

void explore(int r, int c, int len)
{
    if (r == N - 1 && c == N - 1) {                  /* reached the exit */
        path[len] = '\0';
        printf("  %s\n", path);
        paths++;
        return;
    }
    visited[r][c] = 1;                               /* choose */
    for (int d = 0; d < 4; d++) {
        int nr = r + dr[d], nc = c + dc[d];
        if (nr < 0 || nr >= N || nc < 0 || nc >= N) continue;   /* off the grid */
        if (!maze[nr][nc] || visited[nr][nc]) continue;          /* wall or loop */
        path[len] = dname[d];
        explore(nr, nc, len + 1);                    /* explore */
    }
    visited[r][c] = 0;                               /* un-choose */
}

int main(void)
{
    printf("paths:\n");
    explore(0, 0, 0);
    assert(paths == 2);                              /* DDRDRR and DRDDRR */
    return 0;
}
