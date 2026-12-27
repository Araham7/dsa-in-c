/*
 * 02_prefix_sum.c
 * ---------------
 * Topic : Prefix sums - answer "sum of a[l..r]" in O(1) after O(n) setup.
 *
 *   a   =    [ 3,  1,  4,  1,  5,  9]
 *   P   = [0,  3,  4,  8,  9, 14, 23]      P[i] = a[0] + ... + a[i-1]  (P[0] = 0)
 *   sum(l..r) = P[r+1] - P[l]              sum(2..4) = P[5] - P[2] = 14 - 4 = 10 (4+1+5)
 *
 * The extra leading 0 removes the special case l == 0.
 *
 * 2D version: S[i][j] = sum of the rectangle (0,0)..(i-1,j-1)
 *   S[i][j] = g[i-1][j-1] + S[i-1][j] + S[i][j-1] - S[i-1][j-1]   (inclusion-exclusion)
 *   sum of rectangle (r1,c1)..(r2,c2) = S[r2+1][c2+1] - S[r1][c2+1] - S[r2+1][c1] + S[r1][c1]
 */

#include <stdio.h>
#include <assert.h>

int main(void)
{
    int a[] = {3, 1, 4, 1, 5, 9};
    int n = 6;
    long long P[7];
    P[0] = 0;
    for (int i = 0; i < n; i++) P[i + 1] = P[i] + a[i];

    printf("P = ");
    for (int i = 0; i <= n; i++) printf("%lld ", P[i]);
    printf("\n");

    for (int l = 0; l < n; l++)
        for (int r = l; r < n; r++) {
            long long brute = 0;
            for (int k = l; k <= r; k++) brute += a[k];
            assert(P[r + 1] - P[l] == brute);
        }
    printf("sum(2..4) = %lld\n", P[5] - P[2]);

    /* ---- 2D prefix sums ---- */
    enum { R = 3, C = 4 };
    int g[R][C] = { {1, 2, 3, 4},
                    {5, 6, 7, 8},
                    {9, 10, 11, 12} };
    long long S[R + 1][C + 1] = {{0}};
    for (int i = 1; i <= R; i++)
        for (int j = 1; j <= C; j++)
            S[i][j] = g[i - 1][j - 1] + S[i - 1][j] + S[i][j - 1] - S[i - 1][j - 1];

    /* rectangle rows 1..2, cols 1..2 -> 6+7+10+11 = 34 */
    int r1 = 1, c1 = 1, r2 = 2, c2 = 2;
    long long rect = S[r2 + 1][c2 + 1] - S[r1][c2 + 1] - S[r2 + 1][c1] + S[r1][c1];
    printf("sum of rectangle (1,1)-(2,2) = %lld\n", rect);
    assert(rect == 34);
    assert(S[R][C] == 78);                       /* whole grid */
    return 0;
}
