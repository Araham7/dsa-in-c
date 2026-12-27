/*
 * 14_n_queens.c
 * -------------
 * Topic : N-Queens - N x N board par N queens aise rakho ki koi do ek doosre par
 *         hamla na karein (same row, column ya diagonal).
 *
 * Har row mein EK queen rakho, row dar row. Row r ke liye, har woh column c try karo jis par
 * hamla nahi; rakho, row r + 1 par recurse karo, hatao (backtrack).
 *
 * Teen boolean arrays se O(1) safety checks:
 *   col[c]            column c bhara hai
 *   diag1[r + c]      "/" diagonals mein r + c sthir hai   (0 .. 2N-2)
 *   diag2[r - c + N-1] "\" diagonals mein r - c sthir hai  (>= 0 karne ke liye khiskaaya)
 *
 * N = 1..10 ke solutions: 1 0 0 2 10 4 40 92 352 724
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
    if (r == N) {                                  /* saari rows bhar gayi */
        solutions++;
        if (!printed) { print_board(); printed = 1; }
        return;
    }
    for (int c = 0; c < N; c++) {
        if (col[c] || d1[r + c] || d2[r - c + N - 1]) continue;   /* hamla hai */
        col[c] = d1[r + c] = d2[r - c + N - 1] = 1;               /* rakho */
        pos[r] = c;
        solve(r + 1);                                            /* explore */
        col[c] = d1[r + c] = d2[r - c + N - 1] = 0;               /* hatao */
    }
}

int main(void)
{
    long long expect[] = {0, 1, 0, 0, 2, 10, 4, 40, 92, 352, 724};
    for (N = 1; N <= 10; N++) {
        memset(col, 0, sizeof col); memset(d1, 0, sizeof d1); memset(d2, 0, sizeof d2);
        solutions = 0;
        printed = (N != 8);                        /* sirf N = 8 ke liye ek board print karo */
        if (N == 8) printf("One solution for 8 queens:\n");
        solve(0);
        printf("N=%2d: %lld solutions\n", N, solutions);
        assert(solutions == expect[N]);
    }
    return 0;
}
