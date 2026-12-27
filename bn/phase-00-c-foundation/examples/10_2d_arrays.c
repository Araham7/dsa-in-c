/*
 * 10_2d_arrays.c
 * --------------
 * বিষয় : C-তে 2D গ্রিড (ম্যাট্রিক্স) তৈরির তিন উপায়।
 *
 *  (A) Static 2D array        int m[R][C];       - আকার কম্পাইলের সময় নির্দিষ্ট
 *  (B) Array of row pointers  int **m;           - প্রতিটি সারি আলাদা malloc
 *  (C) One flat block         int *m; m[i*C+j]   - একটি malloc, সবচেয়ে দ্রুত, ক্যাশ-বান্ধব
 *
 * স্ট্যাটিক 2D অ্যারে ROW-MAJOR রাখা হয় (আগে পুরো সারি 0, তারপর সারি 1 ...):
 *   m[2][3] = {{1,2,3},{4,5,6}}  -> মেমরি: 1 2 3 4 5 6
 */

#include <stdio.h>
#include <stdlib.h>

#define R 3
#define C 4

/* স্ট্যাটিক 2D অ্যারের জন্য প্যারামিটারে কলাম সংখ্যা জানা থাকতে হবে */
void print_static(int m[][C], int rows)
{
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < C; j++)
            printf("%3d", m[i][j]);
        printf("\n");
    }
}

/* (B) rows x cols সারি-পয়েন্টারের অ্যারে হিসেবে বরাদ্দ করো */
int **alloc_matrix(int rows, int cols)
{
    int **m = malloc(rows * sizeof(int *));     /* 'rows'টি পয়েন্টারের অ্যারে */
    if (m == NULL) return NULL;
    for (int i = 0; i < rows; i++) {
        m[i] = calloc(cols, sizeof(int));        /* প্রতিটি সারি, শূন্যে ভরা    */
        if (m[i] == NULL) {                      /* ব্যর্থ হলে যা পেয়েছি তা মুক্ত করো */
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
        free(m[i]);        /* আগে প্রতিটি সারি মুক্ত করো ...  */
    free(m);               /* ... তারপর পয়েন্টার অ্যারে */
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

    /* (B) পয়েন্টারের অ্যারে - সারি আলাদা দৈর্ঘ্যেরও হতে পারে ("jagged") */
    int rows = 2, cols = 3;
    int **b = alloc_matrix(rows, cols);
    if (b == NULL) return 1;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            b[i][j] = (i + 1) * 10 + j;          /* ঠিক a[i][j]-এর মতো ব্যবহার করো */
    printf("\n(B) array of row pointers:\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) printf("%4d", b[i][j]);
        printf("\n");
    }
    free_matrix(b, rows);

    /* (C) একটি সমতল ব্লক, ইনডেক্স = i * cols + j */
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
