/* Problem 18: Number of islands II (ONLINE): R x C samudra; zameen ek cell
 *             ek baar mein judti hai; HAR jod ke baad islands ki sankhya batao.
 * Har baar flood fill dobara chalana har kadam O(R*C) leta hai. Union-find:
 *   naya land cell: count++; har land padosi ke liye, agar unite() do
 *   alag islands ko merge kare, count--.  Har jod ~O(1).
 * Pehle se zameen wala cell jodne se kuch nahi badalta (ek classic jaal).
 * Har kadam ke baad poore flood-fill count se jaancha gaya.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "dsu.h"
#include "rnd.h"

static const int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};

void islands_online(int R, int C, const int (*add)[2], int k, int *out)
{
    DSU d = dsu_new(R * C);
    char *land = calloc(R * C, 1);
    int count = 0;
    for (int i = 0; i < k; i++) {
        int r = add[i][0], c = add[i][1], id = r * C + c;
        if (!land[id]) {
            land[id] = 1;
            count++;
            for (int q = 0; q < 4; q++) {
                int nr = r + dr[q], nc = c + dc[q];
                if (nr >= 0 && nc >= 0 && nr < R && nc < C && land[nr * C + nc] && dsu_unite(&d, id, nr * C + nc)) count--;
            }
        }
        out[i] = count;
    }
    free(land); dsu_free(&d);
}

static int count_flood(const char *land, int R, int C)
{
    char seen[400] = {0};
    int st[400], n = 0;
    for (int s = 0; s < R * C; s++) {
        if (!land[s] || seen[s]) continue;
        n++;
        int top = 0; st[top++] = s; seen[s] = 1;
        while (top) { int id = st[--top], r = id / C, c = id % C; for (int q = 0; q < 4; q++) { int nr = r + dr[q], nc = c + dc[q]; if (nr >= 0 && nc >= 0 && nr < R && nc < C && land[nr * C + nc] && !seen[nr * C + nc]) { seen[nr * C + nc] = 1; st[top++] = nr * C + nc; } } }
    }
    return n;
}

int main(void)
{
    int add[][2] = {{0, 0}, {0, 1}, {1, 2}, {2, 1}}, out[500];
    islands_online(3, 3, add, 4, out);
    assert(out[0] == 1 && out[1] == 1 && out[2] == 2 && out[3] == 3);
    int a[500][2];
    char land[400];
    for (int it = 0; it < 200; it++) {
        int R = rnd(1, 20), C = rnd(1, 20), k = rnd(1, 500);
        for (int i = 0; i < k; i++) { a[i][0] = rnd(0, R - 1); a[i][1] = rnd(0, C - 1); }
        islands_online(R, C, a, k, out);
        memset(land, 0, sizeof land);
        for (int i = 0; i < k; i++) { land[a[i][0] * C + a[i][1]] = 1; assert(out[i] == count_flood(land, R, C)); }
    }
    printf("p18 OK\n");
    return 0;
}
