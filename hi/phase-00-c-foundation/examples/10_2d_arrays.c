/*
 * 10_2d_arrays.c
 * --------------
 * विषय : C में 2D ग्रिड (मैट्रिक्स) बनाने के तीन तरीके।
 *
 *  (A) Static 2D array        int m[R][C];       - आकार कंपाइल समय पर तय
 *  (B) Array of row pointers  int **m;           - हर पंक्ति अलग से malloc
 *  (C) One flat block         int *m; m[i*C+j]   - एक malloc, सबसे तेज़, कैश के अनुकूल
 *
 * स्टैटिक 2D ऐरे ROW-MAJOR रखे जाते हैं (पहले पूरी पंक्ति 0, फिर पंक्ति 1 ...):
 *   m[2][3] = {{1,2,3},{4,5,6}}  -> मेमोरी: 1 2 3 4 5 6
 */

#include <stdio.h>
#include <stdlib.h>

#define R 3
#define C 4

/* स्टैटिक 2D ऐरे के लिए पैरामीटर में कॉलम संख्या पता होनी चाहिए */
void print_static(int m[][C], int rows)
{
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < C; j++)
            printf("%3d", m[i][j]);
        printf("\n");
    }
}

/* (B) rows x cols को रो पॉइंटरों के ऐरे की तरह आवंटित करें */
int **alloc_matrix(int rows, int cols)
{
    int **m = malloc(rows * sizeof(int *));     /* 'rows' पॉइंटरों का ऐरे */
    if (m == NULL) return NULL;
    for (int i = 0; i < rows; i++) {
        m[i] = calloc(cols, sizeof(int));        /* हर पंक्ति, शून्य से भरी    */
        if (m[i] == NULL) {                      /* विफलता पर जो मिला उसे मुक्त करें */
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
        free(m[i]);        /* पहले हर पंक्ति मुक्त करें ...  */
    free(m);               /* ... फिर पॉइंटर ऐरे */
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

    /* (B) पॉइंटरों का ऐरे - पंक्तियाँ अलग लंबाई की भी हो सकती हैं ("jagged") */
    int rows = 2, cols = 3;
    int **b = alloc_matrix(rows, cols);
    if (b == NULL) return 1;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            b[i][j] = (i + 1) * 10 + j;          /* बिल्कुल a[i][j] की तरह इस्तेमाल करें */
    printf("\n(B) array of row pointers:\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) printf("%4d", b[i][j]);
        printf("\n");
    }
    free_matrix(b, rows);

    /* (C) एक सपाट ब्लॉक, इंडेक्स = i * cols + j */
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
