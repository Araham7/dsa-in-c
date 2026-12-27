/* Problem 29: Generate an n x n matrix filled with 1..n^2 in spiral order.
 *   n = 3:  1 2 3
 *           8 9 4
 *           7 6 5
 * Same boundary-shrinking walk as spiral printing, but writing instead of reading.
 * Alternative shown here: direction vectors + "turn right when blocked".
 */
#include <stdio.h>
#include <assert.h>

void spiral_fill(int n, int m[n][n])
{
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) m[i][j] = 0;
    int dr[] = {0, 1, 0, -1}, dc[] = {1, 0, -1, 0};    /* right, down, left, up */
    int r = 0, c = 0, d = 0;
    for (int v = 1; v <= n * n; v++) {
        m[r][c] = v;
        int nr = r + dr[d], nc = c + dc[d];
        if (nr < 0 || nr >= n || nc < 0 || nc >= n || m[nr][nc] != 0) {
            d = (d + 1) % 4;                            /* blocked: turn right */
            nr = r + dr[d]; nc = c + dc[d];
        }
        r = nr; c = nc;
    }
}

int main(void)
{
    int m3[3][3];
    spiral_fill(3, m3);
    int e[3][3] = { {1, 2, 3}, {8, 9, 4}, {7, 6, 5} };
    for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) assert(m3[i][j] == e[i][j]);
    int m5[5][5];
    spiral_fill(5, m5);
    for (int i = 0; i < 5; i++) { for (int j = 0; j < 5; j++) printf("%3d", m5[i][j]); printf("\n"); }
    assert(m5[2][2] == 25 && m5[1][0] == 16);
    printf("p29 OK\n");
    return 0;
}
