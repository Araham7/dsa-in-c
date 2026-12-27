/* Problem 24: rows x cols matrix (row pointers ka array) ko ek
 *             NAYI cols x rows matrix mein transpose karo.  T[j][i] = M[i][j]
 *
 *   M (2x3)        T (3x2)
 *   1 2 3          1 4
 *   4 5 6          2 5
 *                  3 6
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

int **alloc2d(int r, int c)
{
    int **m = malloc(r * sizeof *m);
    if (!m) return NULL;
    for (int i = 0; i < r; i++) {
        m[i] = malloc(c * sizeof **m);
        if (!m[i]) {                         /* aadhe allocation ko saaf karo */
            while (i-- > 0) free(m[i]);
            free(m);
            return NULL;
        }
    }
    return m;
}

void free2d(int **m, int r)
{
    for (int i = 0; i < r; i++) free(m[i]);
    free(m);
}

int **transpose(int **m, int rows, int cols)
{
    int **t = alloc2d(cols, rows);           /* dimensions swap hue */
    if (!t) return NULL;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            t[j][i] = m[i][j];
    return t;
}

int main(void)
{
    int **m = alloc2d(2, 3);
    assert(m);
    int v = 1;
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 3; j++)
            m[i][j] = v++;

    int **t = transpose(m, 2, 3);
    assert(t);
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 2; j++) printf("%d ", t[i][j]);
        printf("\n");
    }
    assert(t[0][1] == 4 && t[2][0] == 3 && t[2][1] == 6);
    free2d(m, 2);
    free2d(t, 3);
    printf("p24 OK\n");
    return 0;
}
