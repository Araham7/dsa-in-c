/* Problem 30: Search a value in a matrix whose rows AND columns are sorted ascending.
 *   (a) STAIRCASE from the top-right corner: bigger -> go left, smaller -> go down.
 *       Every step removes a row or a column: O(R + C).
 *   (b) DIVIDE AND CONQUER: look at the centre element; it lets you discard one of
 *       the four quadrants and recurse into the other three.
 *       T = 3T(n/4)... -> O(n^1.58) for an n x n matrix - worse than the staircase!
 *       A good reminder that D&C is not automatically the best idea.
 * Both checked against a full scan.
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

#define MAXC 60
static int M[MAXC][MAXC];

int staircase(int R, int C, int x)
{
    int r = 0, c = C - 1;
    while (r < R && c >= 0) {
        if (M[r][c] == x) return 1;
        if (M[r][c] > x) c--; else r++;
    }
    return 0;
}

int dc(int r1, int c1, int r2, int c2, int x)          /* inclusive submatrix */
{
    if (r1 > r2 || c1 > c2) return 0;
    if (x < M[r1][c1] || x > M[r2][c2]) return 0;      /* outside the range of this block */
    int rm = (r1 + r2) / 2, cm = (c1 + c2) / 2;
    if (M[rm][cm] == x) return 1;
    if (M[rm][cm] < x)                                 /* top-left quadrant (all <= centre) is out */
        return dc(r1, cm + 1, rm, c2, x) || dc(rm + 1, c1, r2, c2, x);
    return dc(r1, c1, rm - 1, c2, x) || dc(rm, c1, r2, cm - 1, x);   /* bottom-right (all >= centre) is out */
}

int main(void)
{
    for (int it = 0; it < 300; it++) {
        int R = rnd(1, MAXC), C = rnd(1, MAXC);
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) {
            int up = r ? M[r - 1][c] : 0, left = c ? M[r][c - 1] : 0;
            M[r][c] = (up > left ? up : left) + rnd(0, 3);
        }
        for (int q = 0; q < 50; q++) {
            int x = rnd(0, M[R - 1][C - 1] + 2), want = 0;
            for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) want |= M[r][c] == x;
            assert(staircase(R, C, x) == want && dc(0, 0, R - 1, C - 1, x) == want);
        }
    }
    printf("p30 OK\n");
    return 0;
}
