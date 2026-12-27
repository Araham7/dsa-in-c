/* Problem 05: Kya aadha bhara 9x9 Sudoku board VALID hai (kisi row, column ya 3x3 box
 *             mein koi digit dohraya nahi)? '.' = khaali. (Hal hone laayak hona zaroori nahi.)
 * Teen "seen" tables, har digit par ek bit: row[9], col[9], box[9] 9-bit masks ki tarah.
 * Box index = (r / 3) * 3 + c / 3.
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

int valid_sudoku(char b[9][9])
{
    int row[9] = {0}, col[9] = {0}, box[9] = {0};
    for (int r = 0; r < 9; r++)
        for (int c = 0; c < 9; c++) {
            if (b[r][c] == '.') continue;
            int bit = 1 << (b[r][c] - '1'), x = (r / 3) * 3 + c / 3;
            if ((row[r] & bit) || (col[c] & bit) || (box[x] & bit)) return 0;
            row[r] |= bit; col[c] |= bit; box[x] |= bit;
        }
    return 1;
}

static int slow(char b[9][9])                            /* bhare cells ki har jodi compare karo */
{
    for (int i = 0; i < 81; i++) for (int j = i + 1; j < 81; j++) {
        int r1 = i / 9, c1 = i % 9, r2 = j / 9, c2 = j % 9;
        if (b[r1][c1] == '.' || b[r1][c1] != b[r2][c2]) continue;
        if (r1 == r2 || c1 == c2 || (r1 / 3 == r2 / 3 && c1 / 3 == c2 / 3)) return 0;
    }
    return 1;
}

int main(void)
{
    char ok[9][9] = {
        {'5','3','.','.','7','.','.','.','.'}, {'6','.','.','1','9','5','.','.','.'}, {'.','9','8','.','.','.','.','6','.'},
        {'8','.','.','.','6','.','.','.','3'}, {'4','.','.','8','.','3','.','.','1'}, {'7','.','.','.','2','.','.','.','6'},
        {'.','6','.','.','.','.','2','8','.'}, {'.','.','.','4','1','9','.','.','5'}, {'.','.','.','.','8','.','.','7','9'}};
    assert(valid_sudoku(ok));
    ok[0][0] = '8';                                      /* column 0 mein apne neeche ke 8 se takraata hai */
    assert(!valid_sudoku(ok));
    char b[9][9];
    for (int t = 0; t < 20000; t++) {
        int filled = rnd(0, 20);
        for (int r = 0; r < 9; r++) for (int c = 0; c < 9; c++) b[r][c] = rnd(0, 80) < filled ? (char)('1' + rnd(0, 8)) : '.';
        assert(valid_sudoku(b) == slow(b));
    }
    printf("p05 OK\n");
    return 0;
}
