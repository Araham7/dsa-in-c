/* Problem 20: Binary matrix mein 1s ka sabse bada rectangle.
 * Row dar row, heights[j] = column j mein is row par khatam lagaatar 1s ki sankhya
 * rakho. Tab har row ek histogram hai -> "largest rectangle" lagao (O(C)).
 * Kul O(R * C). Saare rectangles par brute force se jaancha gaya.
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

static long long hist(const int *h, int n)
{
    int st[64], top = 0;
    long long best = 0;
    for (int i = 0; i <= n; i++) {
        int cur = i == n ? 0 : h[i];
        while (top && h[st[top - 1]] >= cur) {
            int j = st[--top], left = top ? st[top - 1] : -1;
            long long a = (long long)h[j] * (i - left - 1);
            if (a > best) best = a;
        }
        st[top++] = i;
    }
    return best;
}

long long maximal_rectangle(int R, int C, int m[R][C])
{
    int h[64] = {0};
    long long best = 0;
    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) h[c] = m[r][c] ? h[c] + 1 : 0;
        long long a = hist(h, C);
        if (a > best) best = a;
    }
    return best;
}

int main(void)
{
    for (int t = 0; t < 200; t++) {
        int R = rnd(1, 8), C = rnd(1, 8);
        int m[R][C];
        for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) m[i][j] = rnd(0, 3) != 0;
        long long best = 0;
        for (int r1 = 0; r1 < R; r1++) for (int r2 = r1; r2 < R; r2++)
            for (int c1 = 0; c1 < C; c1++) for (int c2 = c1; c2 < C; c2++) {
                int ok = 1;
                for (int i = r1; i <= r2 && ok; i++) for (int j = c1; j <= c2; j++) if (!m[i][j]) { ok = 0; break; }
                if (ok && (long long)(r2 - r1 + 1) * (c2 - c1 + 1) > best) best = (long long)(r2 - r1 + 1) * (c2 - c1 + 1);
            }
        assert(maximal_rectangle(R, C, m) == best);
    }
    printf("p20 OK\n");
    return 0;
}
