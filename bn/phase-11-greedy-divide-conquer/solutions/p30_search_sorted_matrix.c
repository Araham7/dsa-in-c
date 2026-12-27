/* সমস্যা 30: এমন matrix-এ মান খোঁজো যার row আর column ascending sorted।
 *   (a) top-right কোণ থেকে STAIRCASE: বড় -> বাঁয়ে যাও, ছোট -> নিচে যাও।
 *       প্রতিটি ধাপ একটি row বা column বাদ দেয়: O(R + C)।
 *   (b) DIVIDE AND CONQUER: centre উপাদান দেখো; এটি চারটি quadrant-এর একটি
 *       বাদ দিতে আর বাকি তিনটিতে recurse করতে দেয়।
 *       T = 3T(n/4)... -> n x n matrix-এ O(n^1.58) - staircase-এর চেয়ে খারাপ!
 *       একটি ভালো মনে করিয়ে দেওয়া যে D&C আপনা থেকে সেরা ভাবনা নয়।
 * দুটোই সম্পূর্ণ scan দিয়ে যাচাই।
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
    if (x < M[r1][c1] || x > M[r2][c2]) return 0;      /* এই block-এর পরিসরের বাইরে */
    int rm = (r1 + r2) / 2, cm = (c1 + c2) / 2;
    if (M[rm][cm] == x) return 1;
    if (M[rm][cm] < x)                                 /* top-left quadrant (সব <= centre) বাদ */
        return dc(r1, cm + 1, rm, c2, x) || dc(rm + 1, c1, r2, c2, x);
    return dc(r1, c1, rm - 1, c2, x) || dc(rm, c1, r2, cm - 1, x);   /* bottom-right (সব >= centre) বাদ */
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
