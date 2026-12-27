/*
 * 15_sudoku_solver.c
 * ------------------
 * Topic : Sudoku by backtracking.
 *
 *   find an empty cell; try digits 1..9 that don't break row/column/box rules;
 *   place, recurse; if recursion fails, erase and try the next digit.
 *   If no digit works, return failure -> the CALLER changes its choice.
 *
 * Speed-ups used here:
 *   - bitmasks row_used[r], col_used[c], box_used[b] make the "is d allowed?"
 *     check O(1)
 *   - always fill the empty cell with the FEWEST options first (MRV heuristic):
 *     it fails fast and prunes the search tree enormously.
 */

#include <stdio.h>
#include <assert.h>

static int g[9][9];
static int row_used[9], col_used[9], box_used[9];   /* bit d set = digit d used */

static int box(int r, int c) { return (r / 3) * 3 + c / 3; }

static void put(int r, int c, int d)   { g[r][c] = d; row_used[r] |= 1 << d; col_used[c] |= 1 << d; box_used[box(r, c)] |= 1 << d; }
static void erase(int r, int c, int d) { g[r][c] = 0; row_used[r] &= ~(1 << d); col_used[c] &= ~(1 << d); box_used[box(r, c)] &= ~(1 << d); }

int solve(void)
{
    int br = -1, bc = -1, best = 10;
    for (int r = 0; r < 9; r++)                   /* find the most constrained empty cell */
        for (int c = 0; c < 9; c++) {
            if (g[r][c]) continue;
            int used = row_used[r] | col_used[c] | box_used[box(r, c)];
            int options = 9 - __builtin_popcount(used >> 1);
            if (options < best) { best = options; br = r; bc = c; }
        }
    if (br < 0) return 1;                          /* no empty cell: solved */
    int used = row_used[br] | col_used[bc] | box_used[box(br, bc)];
    for (int d = 1; d <= 9; d++) {
        if (used & (1 << d)) continue;
        put(br, bc, d);                            /* choose  */
        if (solve()) return 1;                     /* explore */
        erase(br, bc, d);                          /* un-choose */
    }
    return 0;                                      /* dead end */
}

int valid_solution(void)
{
    for (int i = 0; i < 9; i++) {
        int r = 0, c = 0, b = 0;
        for (int j = 0; j < 9; j++) {
            r |= 1 << g[i][j];
            c |= 1 << g[j][i];
            b |= 1 << g[(i / 3) * 3 + j / 3][(i % 3) * 3 + j % 3];
        }
        if (r != 0x3FE || c != 0x3FE || b != 0x3FE) return 0;   /* bits 1..9 set */
    }
    return 1;
}

int main(void)
{
    const char *puzzle =
        "530070000" "600195000" "098000060"
        "800060003" "400803001" "700020006"
        "060000280" "000419005" "000080079";
    for (int i = 0; i < 81; i++) {
        int d = puzzle[i] - '0';
        if (d) put(i / 9, i % 9, d);
    }
    assert(solve());
    for (int r = 0; r < 9; r++) {
        for (int c = 0; c < 9; c++) printf("%d%s", g[r][c], c % 3 == 2 && c < 8 ? " | " : " ");
        printf("\n");
        if (r % 3 == 2 && r < 8) printf("------+-------+------\n");
    }
    assert(valid_solution());
    return 0;
}
