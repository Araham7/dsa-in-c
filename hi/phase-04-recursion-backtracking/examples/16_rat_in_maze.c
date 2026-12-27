/*
 * 16_rat_in_maze.c
 * ----------------
 * विषय : GRID पर backtracking। भूलभुलैया के ऊपर-बाएँ से
 *         नीचे-दाएँ तक हर रास्ता खोजें, खुले cells (1) से Down, Left, Right, Up चलते हुए,
 *         एक रास्ते में किसी cell को दो बार न देखते हुए।
 *
 *   cell को visited चिह्नित करें  ->  4 दिशाएँ आज़माएँ  ->  unmark (backtrack)
 * Unmark करना ज़रूरी है: एक रास्ते का इस्तेमाल किया cell किसी और रास्ते को चाहिए हो सकता है।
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
static const char dname[] = {'D', 'L', 'R', 'U'};   /* lexicographic क्रम */

void explore(int r, int c, int len)
{
    if (r == N - 1 && c == N - 1) {                  /* exit पर पहुँच गए */
        path[len] = '\0';
        printf("  %s\n", path);
        paths++;
        return;
    }
    visited[r][c] = 1;                               /* चुनें */
    for (int d = 0; d < 4; d++) {
        int nr = r + dr[d], nc = c + dc[d];
        if (nr < 0 || nr >= N || nc < 0 || nc >= N) continue;   /* ग्रिड से बाहर */
        if (!maze[nr][nc] || visited[nr][nc]) continue;          /* दीवार या लूप */
        path[len] = dname[d];
        explore(nr, nc, len + 1);                    /* explore */
    }
    visited[r][c] = 0;                               /* un-choose */
}

int main(void)
{
    printf("paths:\n");
    explore(0, 0, 0);
    assert(paths == 2);                              /* DDRDRR और DRDDRR */
    return 0;
}
