/* Problem 36: Brick wall. Each row is a list of brick widths (every row has the
 *             same total width). Draw a vertical line top to bottom crossing the
 *             FEWEST bricks (going through a joint does not cross a brick; the
 *             two outer edges are not allowed).
 *   rows: [1,2,2,1] [3,1,2] [1,3,2] [2,4] [3,1,2] [1,3,1,1] -> 2
 * Count how many rows have a joint at each x position (prefix sums of a row,
 * excluding the last). Answer = rows - (most common joint position).
 */
#include <stdio.h>
#include <assert.h>
#include "hmap.h"
#include "rnd.h"

int least_bricks(int rows, const int *len, const int (*w)[16])
{
    HMap *m = hm_new(64);
    long long best = 0;
    for (int r = 0; r < rows; r++) {
        long long x = 0;
        for (int i = 0; i + 1 < len[r]; i++) {           /* skip the right edge */
            x += w[r][i];
            long long c = ++*hm_ref(m, x, 0);
            if (c > best) best = c;
        }
    }
    hm_free(m);
    return rows - (int)best;
}

int main(void)
{
    int len[] = {4, 3, 3, 2, 3, 4};
    int w[][16] = {{1, 2, 2, 1}, {3, 1, 2}, {1, 3, 2}, {2, 4}, {3, 1, 2}, {1, 3, 1, 1}};
    assert(least_bricks(6, len, (const int (*)[16])w) == 2);
    int L[40], W[40][16];
    for (int t = 0; t < 500; t++) {
        int rows = rnd(1, 40), total = rnd(2, 20);
        for (int r = 0; r < rows; r++) {                 /* random row with exact total */
            int x = 0; L[r] = 0;
            while (x < total) { int b = rnd(1, total - x < 5 ? total - x : 5); W[r][L[r]++] = b; x += b; }
        }
        int want = rows;
        for (int pos = 1; pos < total; pos++) {          /* brute: try every line position */
            int crossed = 0;
            for (int r = 0; r < rows; r++) { int x = 0, joint = 0; for (int i = 0; i < L[r]; i++) { x += W[r][i]; if (x == pos) joint = 1; } crossed += !joint; }
            if (crossed < want) want = crossed;
        }
        assert(least_bricks(rows, L, (const int (*)[16])W) == want);
    }
    printf("p36 OK\n");
    return 0;
}
