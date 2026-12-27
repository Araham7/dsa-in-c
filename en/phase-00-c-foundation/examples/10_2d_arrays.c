/*
 * 10_2d_arrays.c
 * --------------
 * Topic : Three ways to make a 2D grid (matrix) in C.
 *
 *  (A) Static 2D array        int m[R][C];       - size fixed at compile time
 *  (B) Array of row pointers  int **m;           - each row malloc'ed separately
 *  (C) One flat block         int *m; m[i*C+j]   - one malloc, fastest, cache friendly
 *
 * Static 2D arrays are stored ROW-MAJOR (row 0 fully, then row 1 ...):
 *   m[2][3] = {{1,2,3},{4,5,6}}  -> memory: 1 2 3 4 5 6
 */

#include <stdio.h>
#include <stdlib.h>

#define R 3
#define C 4

/* For a static 2D array the column count must be known in the parameter */
void print_static(int m[][C], int rows)
{
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < C; j++)
            printf("%3d", m[i][j]);
        printf("\n");
    }
}

/* (B) allocate rows x cols as array of row pointers */
int **alloc_matrix(int rows, int cols)
{
    int **m = malloc(rows * sizeof(int *));     /* array of 'rows' pointers */
    if (m == NULL) return NULL;
    for (int i = 0; i < rows; i++) {
        m[i] = calloc(cols, sizeof(int));        /* each row, zero-filled    */
        if (m[i] == NULL) {                      /* on failure free what we got */
            for (int k = 0; k < i; k++) free(m[k]);
            free(m);
            return NULL;
        }
    }
    return m;
}

void free_matrix(int **m, int rows)
{
    for (int i = 0; i < rows; i++)
        free(m[i]);        /* free each row first ...  */
    free(m);               /* ... then the pointer array */
}

int main(void)
{
    /* (A) static */
    int a[R][C] = {
        {1, 2, 3, 4},
        {5, 6, 7, 8},
        {9, 10, 11, 12}
    };
    printf("(A) static 2D array:\n");
    print_static(a, R);
    printf("row-major proof: a[1][0] is right after a[0][3]: %s\n",
           (&a[0][3] + 1 == &a[1][0]) ? "yes" : "no");

    /* (B) array of pointers - rows can even have different lengths ("jagged") */
    int rows = 2, cols = 3;
    int **b = alloc_matrix(rows, cols);
    if (b == NULL) return 1;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            b[i][j] = (i + 1) * 10 + j;          /* use exactly like a[i][j] */
    printf("\n(B) array of row pointers:\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) printf("%4d", b[i][j]);
        printf("\n");
    }
    free_matrix(b, rows);

    /* (C) one flat block, index = i * cols + j */
    int *c = malloc(rows * cols * sizeof(int));
    if (c == NULL) return 1;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            c[i * cols + j] = i * cols + j;
    printf("\n(C) flat block:\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) printf("%3d", c[i * cols + j]);
        printf("\n");
    }
    free(c);
    return 0;
}
