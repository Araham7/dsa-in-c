/*
 * 14_n_queens.c
 * -------------
 * Topic : N-Queens - place N queens on an N x N board so that no two attack
 *         each other (same row, column or diagonal).
 *
 * Place ONE queen per row, row by row. For row r, try every column c that is
 * not attacked; place, recurse to row r + 1, remove (backtrack).
 *
 * O(1) safety checks with three boolean arrays:
 *   col[c]            column c is taken
 *   diag1[r + c]      "/" diagonals have constant r + c   (0 .. 2N-2)
 *   diag2[r - c + N-1] "\" diagonals have constant r - c  (shifted to be >= 0)
 *
 * Solutions for N = 1..10: 1 0 0 2 10 4 40 92 352 724
 */

#include <stdio.h>
#include <string.h>
#include <assert.h>

#define MAXN 12
static int N, col[MAXN], d1[2 * MAXN], d2[2 * MAXN], pos[MAXN];
static long long solutions;
static int printed;

static void print_board(void)
{
    for (int r = 0; r < N; r++) {
        for (int c = 0; c < N; c++) printf("%s", pos[r] == c ? " Q" : " .");
        printf("\n");
    }
}

void solve(int r)
{
    if (r == N) {                                  /* all rows filled */
        solutions++;
        if (!printed) { print_board(); printed = 1; }
        return;
    }
    for (int c = 0; c < N; c++) {
        if (col[c] || d1[r + c] || d2[r - c + N - 1]) continue;   /* attacked */
        col[c] = d1[r + c] = d2[r - c + N - 1] = 1;               /* place */
        pos[r] = c;
        solve(r + 1);                                            /* explore */
        col[c] = d1[r + c] = d2[r - c + N - 1] = 0;               /* remove */
    }
}

int main(void)
{
    long long expect[] = {0, 1, 0, 0, 2, 10, 4, 40, 92, 352, 724};
    for (N = 1; N <= 10; N++) {
        memset(col, 0, sizeof col); memset(d1, 0, sizeof d1); memset(d2, 0, sizeof d2);
        solutions = 0;
        printed = (N != 8);                        /* print one board only for N = 8 */
        if (N == 8) printf("One solution for 8 queens:\n");
        solve(0);
        printf("N=%2d: %lld solutions\n", N, solutions);
        assert(solutions == expect[N]);
    }
    return 0;
}
