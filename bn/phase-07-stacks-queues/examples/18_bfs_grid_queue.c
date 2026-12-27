/*
 * 18_bfs_grid_queue.c
 * -------------------
 * বিষয় : Queue-এর সবচেয়ে গুরুত্বপূর্ণ অ্যালগরিদম - BREADTH-FIRST SEARCH (BFS)।
 *         Grid maze-এ shortest path (সবচেয়ে কম ধাপ)। (পূর্ণ BFS তত্ত্ব: Phase 10।)
 *
 * Start ঘর দূরত্ব 0 নিয়ে queue-তে যায়। বারবার একটি ঘর dequeue করো আর
 * তার না-দেখা খোলা প্রতিবেশীদের দূরত্ব + 1 নিয়ে enqueue করো। কারণ queue
 * FIFO, ঘরগুলো দূরত্বের ক্রমে process হয়, তাই প্রথমবার কোনো ঘরে
 * shortest path দিয়েই পৌঁছানো হয়। এখানে BFS শেষ পর্যন্ত চালাই যাতে
 * প্রতিটি ঘরের দূরত্ব print হয় (target dequeue হলেই থামতেও পারো)।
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
            dist[nr][nc] = dist[r][c] + 1;               /* ENQUEUE হলে mark করো, dequeue হলে নয় */
            qr[tail] = nr; qc[tail] = nc; tail++;
        }
    }
    return dist[tr][tc];                                  /* পৌঁছানো না গেলে -1 */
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
