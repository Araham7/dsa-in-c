/* Problem 25: Har grid cell mein ek arrow hai (1 right, 2 left, 3 down, 4 up). Arrow ki
 *             disha mein chalna FREE hai; cell ka arrow badalne ki keemat 1 hai
 *             (isliye kisi aur disha mein chalne ki keemat 1). Top-left se bottom-right
 *             tak pahunchne ki minimum keemat.
 * Edge weights 0 ya 1 hain -> deque ke saath 0-1 BFS, O(R*C).
 * Dijkstra se jaancha gaya.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "heap.h"
#include "rnd.h"

#define MAXC 40
static const int dr[] = {0, 0, 0, 1, -1}, dc[] = {0, 1, -1, 0, 0};   /* index = arrow 1..4 */

int min_cost(int g[][MAXC], int R, int C)
{
    int n = R * C, *dist = malloc(n * sizeof(int)), *dq = malloc(2 * 5 * n * sizeof(int));
    int h = 5 * n, t = 5 * n;                          /* buffer ke beech mein shuru */
    for (int i = 0; i < n; i++) dist[i] = 1 << 30;
    dist[0] = 0; dq[t++] = 0;
    while (h < t) {
        int u = dq[h++], r = u / C, c = u % C;
        for (int k = 1; k <= 4; k++) {
            int nr = r + dr[k], nc = c + dc[k];
            if (nr < 0 || nc < 0 || nr >= R || nc >= C) continue;
            int v = nr * C + nc, w = g[r][c] == k ? 0 : 1;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                if (w == 0) dq[--h] = v; else dq[t++] = v;
            }
        }
    }
    int ans = dist[n - 1];
    free(dist); free(dq);
    return ans;
}

static int dijkstra_ref(int g[][MAXC], int R, int C)
{
    int n = R * C;
    long long dist[MAXC * MAXC];
    for (int i = 0; i < n; i++) dist[i] = 1 << 30;
    Heap hp = {0};
    dist[0] = 0; heap_push(&hp, 0);
    while (hp.n) {
        long long key = heap_pop(&hp), d = key >> 20; int u = (int)(key & 0xFFFFF);
        if (d > dist[u]) continue;
        for (int k = 1; k <= 4; k++) {
            int nr = u / C + dr[k], nc = u % C + dc[k];
            if (nr < 0 || nc < 0 || nr >= R || nc >= C) continue;
            int v = nr * C + nc, w = g[u / C][u % C] == k ? 0 : 1;
            if (d + w < dist[v]) { dist[v] = d + w; heap_push(&hp, (dist[v] << 20) | v); }
        }
    }
    heap_free(&hp);
    return (int)dist[n - 1];
}

int main(void)
{
    int g[MAXC][MAXC] = {{1, 1, 1, 1}, {2, 2, 2, 2}, {1, 1, 1, 1}, {2, 2, 2, 2}};
    assert(min_cost(g, 4, 4) == 3);
    for (int it = 0; it < 300; it++) {
        int R = rnd(1, MAXC), C = rnd(1, MAXC);
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) g[r][c] = rnd(1, 4);
        assert(min_cost(g, R, C) == dijkstra_ref(g, R, C));
    }
    printf("p25 OK\n");
    return 0;
}
