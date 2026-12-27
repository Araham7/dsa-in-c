/* Problem 38: Islands ki sankhya ('1' cells ke jude group, 4-dishaon wale)
 *             recursive flood fill se. Saath hi sabse bade island ka AREA.
 * Explicit stack wale iterative version se cross-check kiya.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "common_rand.h"

#define MX 30
static int R, C;
static char g[MX][MX], h[MX][MX];

int fill(int r, int c)                             /* bhare gaye area ko return karta hai */
{
    if (r < 0 || c < 0 || r >= R || c >= C || g[r][c] != '1') return 0;
    g[r][c] = '0';                                 /* dubo do: kabhi do baar nahi gina jaata */
    return 1 + fill(r + 1, c) + fill(r - 1, c) + fill(r, c + 1) + fill(r, c - 1);
}

void islands_iter(int *count, int *best)
{
    int *st = malloc(MX * MX * 4 * 2 * sizeof *st);
    if (!st) exit(1);
    *count = *best = 0;
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) {
        if (h[i][j] != '1') continue;
        (*count)++;
        int top = 0, area = 0;
        st[top++] = i; st[top++] = j; h[i][j] = '0';
        while (top) {
            int c = st[--top], r = st[--top];
            area++;
            int dr[] = {1, -1, 0, 0}, dc[] = {0, 0, 1, -1};
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nc >= 0 && nr < R && nc < C && h[nr][nc] == '1') { h[nr][nc] = '0'; st[top++] = nr; st[top++] = nc; }
            }
        }
        if (area > *best) *best = area;
    }
    free(st);
}

int main(void)
{
    for (int t = 0; t < 300; t++) {
        R = rnd_range(1, MX); C = rnd_range(1, MX);
        for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) g[i][j] = h[i][j] = rnd_range(0, 2) ? '1' : '0';
        int count = 0, best = 0;
        for (int i = 0; i < R; i++) for (int j = 0; j < C; j++)
            if (g[i][j] == '1') { count++; int a = fill(i, j); if (a > best) best = a; }
        int c2, b2;
        islands_iter(&c2, &b2);
        assert(count == c2 && best == b2);
    }
    printf("p38 OK\n");
    return 0;
}
