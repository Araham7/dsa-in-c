/*
 * 18_bfs_grid_queue.c
 * -------------------
 * Topic : Queue ka sabse zaroori algorithm - BREADTH-FIRST SEARCH (BFS).
 *         Grid maze mein shortest path (sabse kam kadam). (Poori BFS theory: Phase 10.)
 *
 * Start cell distance 0 ke saath queue mein jaata hai. Baar-baar ek cell dequeue karo aur
 * uske bina dekhe khule padosiyon ko distance + 1 ke saath enqueue karo. Kyunki queue
 * FIFO hai, cells distance ke kram mein process hote hain, isliye pehli baar koi cell
 * shortest path se hi pahuncha jaata hai. Yahan hum BFS ko aakhir tak chalne dete hain taaki
 * HAR cell ki distance print ho (target dequeue hote hi ruk bhi sakte ho).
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
            dist[nr][nc] = dist[r][c] + 1;               /* ENQUEUE hone par mark karo, dequeue hone par nahi */
            qr[tail] = nr; qc[tail] = nc; tail++;
        }
    }
    return dist[tr][tc];                                  /* pahunch se bahar ho to -1 */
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
