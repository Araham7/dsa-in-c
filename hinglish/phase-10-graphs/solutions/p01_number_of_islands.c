/* Problem 01: Islands gino ('1' = zameen, 4-directional) - teen tareeke jo sahmat hone chahiye:
 *   (a) DFS flood fill (iterative, explicit stack: badi poori-zameen grid par stack overflow nahi)
 *   (b) BFS flood fill
 *   (c) union-find: har land cell ko uske right aur down land padosiyon se unite karo;
 *       islands = land cells - safal unions
 * Plus SABSE BADE island ka size.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

static const int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};

int islands_dfs(const char *g, int R, int C, int *largest)
{
    char *seen = calloc(R * C, 1);
    int *st = malloc((4 * R * C + 1) * sizeof(int)), n = 0;
    *largest = 0;
    for (int s = 0; s < R * C; s++) {
        if (g[s] != '1' || seen[s]) continue;
        n++;
        int top = 0, size = 0;
        st[top++] = s; seen[s] = 1;
        while (top) {
            int id = st[--top], r = id / C, c = id % C;
            size++;
            for (int k = 0; k < 4; k++) {
                int nr = r + dr[k], nc = c + dc[k];
                if (nr < 0 || nc < 0 || nr >= R || nc >= C) continue;
                int nid = nr * C + nc;
                if (g[nid] == '1' && !seen[nid]) { seen[nid] = 1; st[top++] = nid; }
            }
        }
        if (size > *largest) *largest = size;
    }
    free(seen); free(st);
    return n;
}

int islands_bfs(const char *g, int R, int C)
{
    char *seen = calloc(R * C, 1);
    int *q = malloc(R * C * sizeof(int)), n = 0;
    for (int s = 0; s < R * C; s++) {
        if (g[s] != '1' || seen[s]) continue;
        n++;
        int h = 0, t = 0;
        q[t++] = s; seen[s] = 1;
        while (h < t) {
            int id = q[h++], r = id / C, c = id % C;
            for (int k = 0; k < 4; k++) {
                int nr = r + dr[k], nc = c + dc[k];
                if (nr >= 0 && nc >= 0 && nr < R && nc < C && g[nr * C + nc] == '1' && !seen[nr * C + nc]) { seen[nr * C + nc] = 1; q[t++] = nr * C + nc; }
            }
        }
    }
    free(seen); free(q);
    return n;
}

static int find(int *p, int x) { while (p[x] != x) x = p[x] = p[p[x]]; return x; }
int islands_dsu(const char *g, int R, int C)
{
    int *p = malloc(R * C * sizeof(int)), count = 0;
    for (int i = 0; i < R * C; i++) { p[i] = i; count += g[i] == '1'; }
    for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) {
        if (g[r * C + c] != '1') continue;
        if (c + 1 < C && g[r * C + c + 1] == '1') { int a = find(p, r * C + c), b = find(p, r * C + c + 1); if (a != b) { p[a] = b; count--; } }
        if (r + 1 < R && g[(r + 1) * C + c] == '1') { int a = find(p, r * C + c), b = find(p, (r + 1) * C + c); if (a != b) { p[a] = b; count--; } }
    }
    free(p);
    return count;
}

int main(void)
{
    const char *g = "11000" "11000" "00100" "00011";
    int big;
    assert(islands_dfs(g, 4, 5, &big) == 3 && big == 4 && islands_bfs(g, 4, 5) == 3 && islands_dsu(g, 4, 5) == 3);
    char *x = malloc(300 * 300 + 1);
    for (int it = 0; it < 200; it++) {
        int R = rnd(1, 60), C = rnd(1, 60), density = rnd(1, 9);
        for (int i = 0; i < R * C; i++) x[i] = rnd(0, 9) < density ? '1' : '0';
        int a = islands_dfs(x, R, C, &big);
        assert(a == islands_bfs(x, R, C) && a == islands_dsu(x, R, C));
    }
    memset(x, '1', 300 * 300);                         /* ek bahut bada island: iterative DFS ise sambhaalta hai */
    assert(islands_dfs(x, 300, 300, &big) == 1 && big == 90000);
    free(x);
    printf("p01 OK\n");
    return 0;
}
