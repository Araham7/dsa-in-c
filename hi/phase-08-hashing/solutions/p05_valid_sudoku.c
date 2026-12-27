/* प्रश्न 05: क्या आधा भरा 9x9 Sudoku board VALID है (किसी पंक्ति, स्तंभ या 3x3 box
 *             में कोई अंक दोहराया नहीं)? '.' = ख़ाली। (हल होने लायक होना ज़रूरी नहीं।)
 * तीन "seen" tables, हर अंक पर एक bit: row[9], col[9], box[9] 9-bit masks की तरह।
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

static int slow(char b[9][9])                            /* भरे cells की हर जोड़ी compare करें */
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
    ok[0][0] = '8';                                      /* स्तंभ 0 में अपने नीचे के 8 से टकराता है */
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
