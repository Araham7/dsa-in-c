/*
 * 16_rat_in_maze.c
 * ----------------
 * বিষয় : GRID-এ backtracking। গোলকধাঁধার ওপর-বাম থেকে
 *         নিচ-ডান পর্যন্ত প্রতিটি পথ খোঁজো, খোলা ঘর (1) দিয়ে Down, Left, Right, Up চলে,
 *         একই পথে কোনো ঘর দুবার না দেখে।
 *
 *   ঘরটি visited চিহ্নিত করো  ->  4 দিক চেষ্টা করো  ->  unmark (backtrack)
 * Unmark করা জরুরি: এক পথে ব্যবহৃত ঘর অন্য পথের দরকার হতে পারে।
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
static const char dname[] = {'D', 'L', 'R', 'U'};   /* lexicographic ক্রম */

void explore(int r, int c, int len)
{
    if (r == N - 1 && c == N - 1) {                  /* exit-এ পৌঁছেছি */
        path[len] = '\0';
        printf("  %s\n", path);
        paths++;
        return;
    }
    visited[r][c] = 1;                               /* বাছো */
    for (int d = 0; d < 4; d++) {
        int nr = r + dr[d], nc = c + dc[d];
        if (nr < 0 || nr >= N || nc < 0 || nc >= N) continue;   /* গ্রিডের বাইরে */
        if (!maze[nr][nc] || visited[nr][nc]) continue;          /* দেয়াল বা লুপ */
        path[len] = dname[d];
        explore(nr, nc, len + 1);                    /* explore */
    }
    visited[r][c] = 0;                               /* un-choose */
}

int main(void)
{
    printf("paths:\n");
    explore(0, 0, 0);
    assert(paths == 2);                              /* DDRDRR আর DRDDRR */
    return 0;
}
