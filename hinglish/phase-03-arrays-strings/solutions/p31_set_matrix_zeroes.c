/* Problem 31: Agar koi cell 0 hai, to uski poori row aur column 0 karo. O(1) extra space use karo.
 * PEHLI ROW aur PEHLE COLUMN ko marker arrays ki tarah use karo:
 *   m[i][0] = 0 matlab "row i zero karni hai", m[0][j] = 0 matlab "column j".
 *   Kyunki m[0][0] dono ka kaam karta, column 0 ke liye alag flag rakho.
 * Pehle andar ke cells process karo, phir pehli row/column sabse aakhir mein.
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
    for (int i = R - 1; i >= 0; i--) {            /* neeche se upar taaki row 0 ke markers overwrite hone se pehle padhe jaayein */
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
