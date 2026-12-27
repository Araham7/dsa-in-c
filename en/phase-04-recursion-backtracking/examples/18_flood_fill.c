/*
 * 18_flood_fill.c
 * ---------------
 * Topic : Recursion on a grid WITHOUT backtracking (cells stay marked).
 *         "Paint bucket" tool: recolour the connected area around a cell.
 *         Counting islands = how many times we start a new flood fill.
 *
 *   fill(r, c): if out of bounds or not the old colour -> return
 *               recolour (r, c); fill the 4 neighbours
 * Each cell is recoloured once -> O(R * C). (Phase 10 calls this DFS.)
 */

#include <stdio.h>
#include <assert.h>

#define R 5
#define C 6
static char grid[R][C + 1] = {
    "11000.",
    "11010.",
    "00011.",
    "10000.",
    "11011.",
};

void fill(int r, int c, char from, char to)
{
    if (r < 0 || r >= R || c < 0 || c >= C) return;   /* off the map */
    if (grid[r][c] != from) return;                    /* water or already visited */
    grid[r][c] = to;
    fill(r + 1, c, from, to);
    fill(r - 1, c, from, to);
    fill(r, c + 1, from, to);
    fill(r, c - 1, from, to);
}

int main(void)
{
    int islands = 0;
    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++)
            if (grid[r][c] == '1') {
                islands++;
                fill(r, c, '1', (char)('A' + islands - 1));   /* label each island */
            }
    for (int r = 0; r < R; r++) printf("%s\n", grid[r]);
    printf("islands: %d\n", islands);
    assert(islands == 4);
    return 0;
}
