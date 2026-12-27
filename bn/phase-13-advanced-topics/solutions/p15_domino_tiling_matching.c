/* সমস্যা 15: Grid-এ কিছু blocked cell ('#')। Free cell-এ overlap ছাড়া
 *             যত সম্ভব 1x2 domino বসাও।
 * Grid দাবার বোর্ডের মতো রাঙাও: প্রতিটি domino একটি কালো আর একটি সাদা
 * cell ঢাকে। তাই উত্তর কালো আর সাদা free cell-এর মধ্যে maximum bipartite matching,
 * প্রতিবেশীদের মধ্যে edge-সহ। (Kuhn's algorithm।)
 * Cell-এর ওপর নির্ভুল bitmask DP দিয়ে যাচাই (16 cell পর্যন্ত grid-এ ঠিক)।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

static int R, C, blocked[4][4], matchW[16], seen[16];

static int aug(int b)                                  /* b = কালো cell index r*C+c */
{
    int r = b / C, c = b % C, dr[] = {1, -1, 0, 0}, dc[] = {0, 0, 1, -1};
    for (int d = 0; d < 4; d++) {
        int nr = r + dr[d], nc = c + dc[d], w = nr * C + nc;
        if (nr < 0 || nr >= R || nc < 0 || nc >= C || blocked[nr][nc] || seen[w]) continue;
        seen[w] = 1;
        if (matchW[w] < 0 || aug(matchW[w])) { matchW[w] = b; return 1; }
    }
    return 0;
}
int max_dominoes(void)
{
    int k = 0;
    memset(matchW, -1, sizeof matchW);
    for (int r = 0; r < R; r++) for (int c = 0; c < C; c++)
        if (!blocked[r][c] && (r + c) % 2 == 0) { memset(seen, 0, sizeof seen); k += aug(r * C + c); }
    return k;
}

static int memo[1 << 16];
static int dp(int used)                                /* used = আগেই নির্ধারিত cell */
{
    int all = (1 << (R * C)) - 1;
    if (used == all) return 0;
    if (memo[used] >= 0) return memo[used];
    int i = __builtin_ctz(~used), r = i / C, c = i % C;   /* প্রথম অনির্ধারিত cell */
    int best = dp(used | 1 << i);                      /* ফাঁকা রাখো */
    if (c + 1 < C && !(used >> (i + 1) & 1)) { int x = 1 + dp(used | 1 << i | 1 << (i + 1)); if (x > best) best = x; }
    if (r + 1 < R && !(used >> (i + C) & 1)) { int x = 1 + dp(used | 1 << i | 1 << (i + C)); if (x > best) best = x; }
    return memo[used] = best;
}

int main(void)
{
    for (int it = 0; it < 1500; it++) {
        R = rnd(1, 4); C = rnd(1, 4);
        int start = 0;
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) { blocked[r][c] = rnd(0, 3) == 0; if (blocked[r][c]) start |= 1 << (r * C + c); }
        memset(memo, -1, sizeof(int) << (R * C));
        assert(max_dominoes() == dp(start));
    }
    printf("p15 OK\n");
    return 0;
}
