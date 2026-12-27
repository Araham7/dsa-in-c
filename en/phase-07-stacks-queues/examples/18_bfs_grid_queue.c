/*
 * 18_bfs_grid_queue.c
 * -------------------
 * Topic : The queue's most important algorithm - BREADTH-FIRST SEARCH (BFS).
 *         Shortest path (fewest steps) in a grid maze. (Full BFS theory: Phase 10.)
 *
 * Start cell goes into the queue with distance 0. Repeatedly dequeue a cell and
 * enqueue its unvisited open neighbours with distance + 1. Because the queue is
 * FIFO, cells are processed in order of distance, so the first time a cell is
 * reached it is by a shortest path. Here we let BFS run to the end to print the
 * distance of EVERY cell (you could also stop as soon as the target is dequeued).
 * O(R * C).
 *
 *   S . . # .
 *   # # . # .
 *   . . . . .
 *   . # # # T
 */

#include <stdio.h>
#include <string.h>
#include <assert.h>

#define R 4
#define C 5
static const char *maze[R] = {"S..#.", "##.#.", ".....", ".###T"};

int bfs(int sr, int sc, int tr, int tc, int dist[R][C])
{
    int qr[R * C], qc[R * C], head = 0, tail = 0;
    memset(dist, -1, sizeof(int) * R * C);
    dist[sr][sc] = 0;
    qr[tail] = sr; qc[tail] = sc; tail++;
    int dr[] = {1, -1, 0, 0}, dc[] = {0, 0, 1, -1};
    while (head < tail) {
        int r = qr[head], c = qc[head]; head++;          /* dequeue */
        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 0 || nc < 0 || nr >= R || nc >= C) continue;
            if (maze[nr][nc] == '#' || dist[nr][nc] != -1) continue;
            dist[nr][nc] = dist[r][c] + 1;               /* mark when ENQUEUED, not when dequeued */
            qr[tail] = nr; qc[tail] = nc; tail++;
        }
    }
    return dist[tr][tc];                                  /* -1 if unreachable */
}

int main(void)
{
    int dist[R][C];
    int d = bfs(0, 0, 3, 4, dist);
    printf("shortest path length = %d\ndistance map:\n", d);
    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) {
            if (maze[r][c] == '#') printf("  #");
            else printf("%3d", dist[r][c]);
        }
        printf("\n");
    }
    assert(d == 7);
    return 0;
}
