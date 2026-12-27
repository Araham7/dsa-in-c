/* সমস্যা 24: Dungeon game। একজন knight top-left থেকে শুরু করে শুধু right/down চলে
 *             bottom-right-এ princess-এর কাছে পৌঁছাতে হবে। Cell মান তার health-এ যোগ হয় (বা
 *             ঋণাত্মক হলে বিয়োগ হয়), যা সবসময় >= 1 থাকতে হবে।
 *             ন্যূনতম শুরুর health?
 * সামনে যাওয়া কাজ করে না (এখন পর্যন্ত সেরা path-এ পরে বেশি health লাগতে পারে)।
 * Princess থেকে উল্টো ভরো:
 *   need[r][c] = max(1, min(need[r+1][c], need[r][c+1]) - g[r][c])
 * "need" = cell (r, c)-তে ঢোকার সময় প্রয়োজনীয় ন্যূনতম health।
 * Brute force দিয়ে যাচাই: প্রতিটি path-এর জন্য প্রয়োজনীয় শুরুর health
 * 1 - (তার বরাবর ন্যূনতম prefix sum), অন্তত 1; path-গুলোর ওপর ন্যূনতম নাও।
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

#define MAXC 12
int min_health(int R, int C, int g[][MAXC])
{
    int need[MAXC + 1][MAXC + 1];
    for (int r = R - 1; r >= 0; r--) for (int c = C - 1; c >= 0; c--) {
        int next;
        if (r == R - 1 && c == C - 1) next = 1;        /* শেষ cell-এর পর তাকে শুধু বেঁচে থাকতে হবে */
        else if (r == R - 1) next = need[r][c + 1];
        else if (c == C - 1) next = need[r + 1][c];
        else next = need[r + 1][c] < need[r][c + 1] ? need[r + 1][c] : need[r][c + 1];
        int h = next - g[r][c];
        need[r][c] = h < 1 ? 1 : h;
    }
    return need[0][0];
}

static int best;
static void paths(int r, int c, int R, int C, int g[][MAXC], int sum, int minpref)
{
    sum += g[r][c];
    if (sum < minpref) minpref = sum;
    if (r == R - 1 && c == C - 1) { int h = 1 - minpref; if (h < 1) h = 1; if (h < best) best = h; return; }
    if (r + 1 < R) paths(r + 1, c, R, C, g, sum, minpref);
    if (c + 1 < C) paths(r, c + 1, R, C, g, sum, minpref);
}

int main(void)
{
    int d[MAXC][MAXC] = {{-2, -3, 3}, {-5, -10, 1}, {10, 30, -5}};
    assert(min_health(3, 3, d) == 7);
    int g[MAXC][MAXC];
    for (int it = 0; it < 3000; it++) {
        int R = rnd(1, 7), C = rnd(1, 7);
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) g[r][c] = rnd(-10, 6);
        best = 1 << 30;
        paths(0, 0, R, C, g, 0, 0);
        assert(min_health(R, C, g) == best);
    }
    printf("p24 OK\n");
    return 0;
}
