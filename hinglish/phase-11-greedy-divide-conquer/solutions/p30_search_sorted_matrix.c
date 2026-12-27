/* Problem 30: Aise matrix mein value search karo jiski rows AUR columns ascending sorted hain.
 *   (a) top-right kone se STAIRCASE: bada -> left jao, chhota -> neeche jao.
 *       Har kadam ek row ya column hataata hai: O(R + C).
 *   (b) DIVIDE AND CONQUER: centre element dekho; yeh tumhe chaar quadrants mein se ek
 *       hataane deta hai aur baaki teen mein recurse karne deta hai.
 *       T = 3T(n/4)... -> n x n matrix ke liye O(n^1.58) - staircase se bura!
 *       Ek achhi yaad dilaana ki D&C apne aap sabse achha idea nahi hota.
 * Dono poore scan se jaanche gaye.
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
    if (x < M[r1][c1] || x > M[r2][c2]) return 0;      /* is block ki range se bahar */
    int rm = (r1 + r2) / 2, cm = (c1 + c2) / 2;
    if (M[rm][cm] == x) return 1;
    if (M[rm][cm] < x)                                 /* top-left quadrant (sab <= centre) bahar */
        return dc(r1, cm + 1, rm, c2, x) || dc(rm + 1, c1, r2, c2, x);
    return dc(r1, c1, rm - 1, c2, x) || dc(rm, c1, r2, cm - 1, x);   /* bottom-right (sab >= centre) bahar */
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
