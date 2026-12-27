/*
 * 10_2d_arrays.c
 * --------------
 * Topic : C mein 2D grid (matrix) banane ke teen tareeke.
 *
 *  (A) Static 2D array        int m[R][C];       - size compile time par tay
 *  (B) Array of row pointers  int **m;           - har row alag se malloc
 *  (C) One flat block         int *m; m[i*C+j]   - ek malloc, sabse tez, cache friendly
 *
 * Static 2D arrays ROW-MAJOR store hote hain (pehle poori row 0, phir row 1 ...):
 *   m[2][3] = {{1,2,3},{4,5,6}}  -> memory: 1 2 3 4 5 6
 */

#include <stdio.h>
#include <stdlib.h>

#define R 3
#define C 4

/* Static 2D array ke liye parameter mein column count pata hona chahiye */
void print_static(int m[][C], int rows)
{
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < C; j++)
            printf("%3d", m[i][j]);
        printf("\n");
    }
}

/* (B) rows x cols ko row pointers ke array ki tarah allocate karo */
int **alloc_matrix(int rows, int cols)
{
    int **m = malloc(rows * sizeof(int *));     /* 'rows' pointers ka array */
    if (m == NULL) return NULL;
    for (int i = 0; i < rows; i++) {
        m[i] = calloc(cols, sizeof(int));        /* har row, zero se bhari    */
        if (m[i] == NULL) {                      /* failure par jo mila wo free karo */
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
        free(m[i]);        /* pehle har row free karo ...  */
    free(m);               /* ... phir pointer array */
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

    /* (B) pointers ka array - rows alag lambai ki bhi ho sakti hain ("jagged") */
    int rows = 2, cols = 3;
    int **b = alloc_matrix(rows, cols);
    if (b == NULL) return 1;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            b[i][j] = (i + 1) * 10 + j;          /* bilkul a[i][j] ki tarah use karo */
    printf("\n(B) array of row pointers:\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) printf("%4d", b[i][j]);
        printf("\n");
    }
    free_matrix(b, rows);

    /* (C) ek flat block, index = i * cols + j */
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
