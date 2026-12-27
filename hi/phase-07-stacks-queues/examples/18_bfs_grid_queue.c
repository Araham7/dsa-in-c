/*
 * 18_bfs_grid_queue.c
 * -------------------
 * विषय : Queue का सबसे ज़रूरी एल्गोरिदम - BREADTH-FIRST SEARCH (BFS)।
 *         Grid maze में shortest path (सबसे कम कदम)। (पूरा BFS सिद्धांत: Phase 10।)
 *
 * Start cell दूरी 0 के साथ queue में जाता है। बार-बार एक cell dequeue करें और
 * उसके बिना देखे खुले पड़ोसियों को दूरी + 1 के साथ enqueue करें। क्योंकि queue
 * FIFO है, cells दूरी के क्रम में process होते हैं, इसलिए पहली बार कोई cell
 * shortest path से ही पहुँचा जाता है। यहाँ हम BFS को अंत तक चलने देते हैं ताकि
 * हर cell की दूरी print हो (target dequeue होते ही रुक भी सकते हैं)।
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
            dist[nr][nc] = dist[r][c] + 1;               /* ENQUEUE होने पर mark करें, dequeue होने पर नहीं */
            qr[tail] = nr; qc[tail] = nc; tail++;
        }
    }
    return dist[tr][tc];                                  /* पहुँच से बाहर हो तो -1 */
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
