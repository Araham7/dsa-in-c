/* Problem 31: If a cell is 0, set its entire row and column to 0. Use O(1) extra space.
 * Use the FIRST ROW and FIRST COLUMN as marker arrays:
 *   m[i][0] = 0 means "row i must be zeroed", m[0][j] = 0 means "column j".
 *   Because m[0][0] would serve both, keep a separate flag for column 0.
 * Process the inner cells first, then the first row/column last.
 */
#include <stdio.h>
#include <assert.h>
#include "common_rand.h"

void set_zeroes(int R, int C, int m[R][C])
{
    int col0 = 0;
    for (int i = 0; i < R; i++) {
        if (m[i][0] == 0) col0 = 1;
        for (int j = 1; j < C; j++)
            if (m[i][j] == 0) { m[i][0] = 0; m[0][j] = 0; }
    }
    for (int i = R - 1; i >= 0; i--) {            /* bottom-up so row 0 markers are read before being overwritten */
        for (int j = C - 1; j >= 1; j--)
            if (m[i][0] == 0 || m[0][j] == 0) m[i][j] = 0;
        if (col0) m[i][0] = 0;
    }
}

int main(void)
{
    for (int t = 0; t < 500; t++) {
        int R = rnd_range(1, 8), C = rnd_range(1, 8);
        int a[R][C], orig[8][8];
        for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) a[i][j] = orig[i][j] = (rnd_range(0, 6) == 0) ? 0 : rnd_range(1, 9);
        set_zeroes(R, C, a);
        for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) {
            int zero = 0;
            for (int k = 0; k < C; k++) zero |= (orig[i][k] == 0);
            for (int k = 0; k < R; k++) zero |= (orig[k][j] == 0);
            assert(a[i][j] == (zero ? 0 : orig[i][j]));
        }
    }
    printf("p31 OK\n");
    return 0;
}
