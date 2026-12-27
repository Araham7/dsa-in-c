/* Problem 31: Word search. Does the word exist in the grid, built from
 *             horizontally/vertically adjacent cells, each cell used once?
 *   board ABCE / SFCS / ADEE:  "ABCCED" yes, "SEE" yes, "ABCB" no
 * For every start cell: DFS matching word[k]; temporarily overwrite the cell
 * with '#' to mark it used, restore after (backtrack).
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

#define R 3
#define C 4
static char b[R][C + 1] = {"ABCE", "SFCS", "ADEE"};

int dfs(int r, int c, const char *w)
{
    if (*w == '\0') return 1;                               /* matched everything */
    if (r < 0 || c < 0 || r >= R || c >= C || b[r][c] != *w) return 0;
    char save = b[r][c];
    b[r][c] = '#';                                          /* mark used */
    int ok = dfs(r + 1, c, w + 1) || dfs(r - 1, c, w + 1) || dfs(r, c + 1, w + 1) || dfs(r, c - 1, w + 1);
    b[r][c] = save;                                         /* restore */
    return ok;
}

int exist(const char *w)
{
    for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) if (dfs(r, c, w)) return 1;
    return 0;
}

int main(void)
{
    assert(exist("ABCCED") && exist("SEE") && !exist("ABCB"));
    assert(exist("ADFBCCEESE"));        /* snakes through 10 cells: A D F B C C E E S E */
    assert(!exist("ABCESCFSADEEE"));    /* 13 letters but the board has only 12 cells */
    assert(exist("A") && !exist("Z") && exist("ESCF"));
    char copy[R][C + 1];
    memcpy(copy, b, sizeof b);
    exist("ABCCED");
    assert(memcmp(copy, b, sizeof b) == 0);                 /* board restored after search */
    printf("p31 OK\n");
    return 0;
}
