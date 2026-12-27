/* Problem 32: n rows wala Pascal's triangle JAGGED array ke roop mein banao
 *             (row i mein i+1 elements), print karo, free karo.
 *
 *        1
 *       1 1
 *      1 2 1
 *     1 3 3 1
 *   row[i][j] = row[i-1][j-1] + row[i-1][j], kinare 1 hain.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

int **pascal(int n)
{
    int **t = malloc(n * sizeof *t);
    if (!t) return NULL;
    for (int i = 0; i < n; i++) {
        t[i] = malloc((i + 1) * sizeof **t);   /* row i mein i+1 numbers hain */
        if (!t[i]) { while (i-- > 0) free(t[i]); free(t); return NULL; }
        t[i][0] = t[i][i] = 1;                 /* kinare */
        for (int j = 1; j < i; j++)
            t[i][j] = t[i - 1][j - 1] + t[i - 1][j];
    }
    return t;
}

int main(void)
{
    int n = 6;
    int **t = pascal(n);
    assert(t);
    for (int i = 0; i < n; i++) {
        printf("%*s", (n - i - 1) * 2, "");    /* indentation (khiskana) */
        for (int j = 0; j <= i; j++) printf("%4d", t[i][j]);
        printf("\n");
    }
    assert(t[4][2] == 6 && t[5][2] == 10);
    for (int i = 0; i < n; i++) free(t[i]);
    free(t);
    printf("p32 OK\n");
    return 0;
}
