/* Example 13: STRASSEN matrix multiplication: 8 ki jagah 7 half-size products.
 *
 * Har n x n matrix ko chaar n/2 x n/2 blocks mein todo. Seedhe tareeke ko
 * 8 block products chahiye: T(n) = 8T(n/2) + O(n^2) = O(n^3).
 * Strassen ne 7 chaalaak combinations dhoondhe (M1..M7):
 *   T(n) = 7T(n/2) + O(n^2) = O(n^log2(7)) = O(n^2.807)
 * Vyavhaar mein yeh sirf bade matrices ke liye jeetta hai aur floats ke saath kam numerically stable hai;
 * libraries ise kam use karti hain. Yeh "kam recursive calls" "saste combine" se behtar hai ka
 * SABSE classic udaharan hai.
 * Yahan n power of two hai; n = 32 ke neeche hum saada triple loop use karte hain.
 * Saade O(n^3) product se jaancha gaya (integers, isliye results exact hain).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "../solutions/rnd.h"

typedef long long ll;
/* matrices explicit row stride 's' ke saath row-major rakhe hain taaki blocks padhne ke liye copy na karne padein */
static void naive(const ll *A, int sa, const ll *B, int sb, ll *C, int sc, int n)
{
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) {
        ll s = 0;
        for (int k = 0; k < n; k++) s += A[i * sa + k] * B[k * sb + j];
        C[i * sc + j] = s;
    }
}
static void add(const ll *A, int sa, const ll *B, int sb, ll *C, int n, int sign)   /* C (stride n) = A +/- B */
{
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) C[i * n + j] = A[i * sa + j] + sign * B[i * sb + j];
}

void strassen(const ll *A, int sa, const ll *B, int sb, ll *C, int sc, int n)
{
    if (n <= 32) { naive(A, sa, B, sb, C, sc, n); return; }
    int h = n / 2;
    const ll *A11 = A, *A12 = A + h, *A21 = A + h * sa, *A22 = A + h * sa + h;
    const ll *B11 = B, *B12 = B + h, *B21 = B + h * sb, *B22 = B + h * sb + h;
    ll *M[7], *T1 = malloc(h * h * sizeof(ll)), *T2 = malloc(h * h * sizeof(ll));
    for (int i = 0; i < 7; i++) M[i] = malloc(h * h * sizeof(ll));
    add(A11, sa, A22, sa, T1, h, 1);  add(B11, sb, B22, sb, T2, h, 1);  strassen(T1, h, T2, h, M[0], h, h);   /* M1 = (A11+A22)(B11+B22) */
    add(A21, sa, A22, sa, T1, h, 1);                                    strassen(T1, h, B11, sb, M[1], h, h); /* M2 = (A21+A22) B11 */
    add(B12, sb, B22, sb, T2, h, -1);                                   strassen(A11, sa, T2, h, M[2], h, h); /* M3 = A11 (B12-B22) */
    add(B21, sb, B11, sb, T2, h, -1);                                   strassen(A22, sa, T2, h, M[3], h, h); /* M4 = A22 (B21-B11) */
    add(A11, sa, A12, sa, T1, h, 1);                                    strassen(T1, h, B22, sb, M[4], h, h); /* M5 = (A11+A12) B22 */
    add(A21, sa, A11, sa, T1, h, -1); add(B11, sb, B12, sb, T2, h, 1);  strassen(T1, h, T2, h, M[5], h, h);   /* M6 = (A21-A11)(B11+B12) */
    add(A12, sa, A22, sa, T1, h, -1); add(B21, sb, B22, sb, T2, h, 1);  strassen(T1, h, T2, h, M[6], h, h);   /* M7 = (A12-A22)(B21+B22) */
    for (int i = 0; i < h; i++) for (int j = 0; j < h; j++) {
        int k = i * h + j;
        C[i * sc + j]           = M[0][k] + M[3][k] - M[4][k] + M[6][k];   /* C11 */
        C[i * sc + j + h]       = M[2][k] + M[4][k];                      /* C12 */
        C[(i + h) * sc + j]     = M[1][k] + M[3][k];                      /* C21 */
        C[(i + h) * sc + j + h] = M[0][k] - M[1][k] + M[2][k] + M[5][k];  /* C22 */
    }
    for (int i = 0; i < 7; i++) free(M[i]);
    free(T1); free(T2);
}

int main(void)
{
    for (int n = 1; n <= 128; n *= 2) {
        ll *A = malloc(n * n * sizeof(ll)), *B = malloc(n * n * sizeof(ll)), *C = malloc(n * n * sizeof(ll)), *D = malloc(n * n * sizeof(ll));
        for (int i = 0; i < n * n; i++) { A[i] = rnd(-100, 100); B[i] = rnd(-100, 100); }
        strassen(A, n, B, n, C, n, n);
        naive(A, n, B, n, D, n, n);
        assert(memcmp(C, D, n * n * sizeof(ll)) == 0);
        free(A); free(B); free(C); free(D);
    }
    printf("Strassen OK (n = 1 .. 128)\n");
    return 0;
}
