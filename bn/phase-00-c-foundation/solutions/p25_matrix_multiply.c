/* সমস্যা 25: সমতল অ্যারে দিয়ে A (n x m)-কে B (m x p) দিয়ে গুণ করো।
 *             C[i][j] = k-এর ওপর A[i][k] * B[k][j]-এর যোগফল
 *             'cols' কলামের ম্যাট্রিক্সে (i, j)-এর সমতল ইনডেক্স: i*cols + j
 * সময় O(n*m*p)
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

int *mat_mul(const int *A, const int *B, int n, int m, int p)
{
    int *C = calloc((size_t)n * p, sizeof *C);   /* শূন্য: আমরা যোগফল জমাই */
    if (!C) return NULL;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < p; j++)
            for (int k = 0; k < m; k++)
                C[i * p + j] += A[i * m + k] * B[k * p + j];
    return C;
}

int main(void)
{
    /* A = 2x3, B = 3x2 */
    int A[] = {1, 2, 3,
               4, 5, 6};
    int B[] = {7,  8,
               9,  10,
               11, 12};
    int *C = mat_mul(A, B, 2, 3, 2);
    assert(C);
    /* প্রত্যাশিত: [58 64; 139 154] */
    printf("%d %d\n%d %d\n", C[0], C[1], C[2], C[3]);
    assert(C[0] == 58 && C[1] == 64 && C[2] == 139 && C[3] == 154);
    free(C);
    printf("p25 OK\n");
    return 0;
}
