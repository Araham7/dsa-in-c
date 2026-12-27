/* সমস্যা 06: ঘেরা অঞ্চল দখল করো: প্রতিটি 'O' অঞ্চল যা border ছোঁয় না
 *             'X' হয়ে যায়।
 *   X X X X        X X X X
 *   X O O X   ->   X X X X
 *   X X O X        X X X X
 *   X O X X        X O X X      (নিচের O border ছোঁয়: সে টিকে যায়)
 * উল্টো ভাবো: BORDER-এর সাথে যুক্ত 'O' নিরাপদ। তাদের 'S' mark করো (সব border O থেকে
 * multi-source BFS), বাকি প্রতিটি 'O'-কে 'X' করো, তারপর 'S'-কে আবার 'O'।
 * এর সাথে যাচাই: O টিকে থাকে যদি এবং কেবল যদি O-এর কোনো path border-এ পৌঁছায়।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

#define MAXC 30
static const int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};

void capture(char b[][MAXC + 1], int R, int C)
{
    int q[MAXC * MAXC], h = 0, t = 0;
    for (int r = 0; r < R; r++) for (int c = 0; c < C; c++)
        if ((r == 0 || c == 0 || r == R - 1 || c == C - 1) && b[r][c] == 'O') { b[r][c] = 'S'; q[t++] = r * MAXC + c; }
    while (h < t) {
        int id = q[h++], r = id / MAXC, c = id % MAXC;
        for (int k = 0; k < 4; k++) {
            int nr = r + dr[k], nc = c + dc[k];
            if (nr >= 0 && nc >= 0 && nr < R && nc < C && b[nr][nc] == 'O') { b[nr][nc] = 'S'; q[t++] = nr * MAXC + nc; }
        }
    }
    for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) b[r][c] = b[r][c] == 'S' ? 'O' : 'X';
}

int main(void)
{
    char b[MAXC][MAXC + 1] = {"XXXX", "XOOX", "XXOX", "XOXX"};
    capture(b, 4, 4);
    assert(!strcmp(b[1], "XXXX") && !strcmp(b[2], "XXXX") && !strcmp(b[3], "XOXX"));
    char g[MAXC][MAXC + 1], orig[MAXC][MAXC + 1];
    for (int it = 0; it < 200; it++) {
        int R = rnd(1, 20), C = rnd(1, 20);
        for (int r = 0; r < R; r++) { for (int c = 0; c < C; c++) g[r][c] = rnd(0, 2) ? 'O' : 'X'; g[r][C] = '\0'; }
        memcpy(orig, g, sizeof g);
        capture(g, R, C);
        static char safe[MAXC][MAXC];                  /* reference: কিছু না বদলানো পর্যন্ত "safe" বাড়াও */
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) safe[r][c] = orig[r][c] == 'O' && (r == 0 || c == 0 || r == R - 1 || c == C - 1);
        for (int changed = 1; changed; ) {
            changed = 0;
            for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) if (orig[r][c] == 'O' && !safe[r][c])
                for (int k = 0; k < 4; k++) { int a = r + dr[k], d = c + dc[k]; if (a >= 0 && d >= 0 && a < R && d < C && safe[a][d]) { safe[r][c] = 1; changed = 1; break; } }
        }
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) assert(g[r][c] == (safe[r][c] ? 'O' : 'X'));
    }
    printf("p06 OK\n");
    return 0;
}
