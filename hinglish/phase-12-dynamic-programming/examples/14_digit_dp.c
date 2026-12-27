/* Example 14: DIGIT DP - [0, N] mein digit property wale numbers gino, N 10^18 tak.
 *   (a) kitne numbers <= N ka digit sum exact S hai?
 *   (b) kitne numbers <= N mein koi do barabar PAAS ke digits NAHI hain?
 * N ke digits par left se chalo. STATE: (position, extra jaankari, "tight").
 *   tight = 1 jab tak ab tak ka har digit N ke digit ke barabar hai -> agla digit zyada se zyada
 *           N ke digit tak ja sakta hai; ek baar chhota digit chuna, hum free hain (0..9).
 *   Sirf non-tight states memoise karo (tight sirf ek path par hota hai).
 * (b) ko "started" bhi chahiye (leading zeros asli digits nahi hain: 0 0 7 bas 7 hai).
 * Asli zindagi: ek range mein valid IDs / registration numbers ginna, "A aur B ke beech kitni
 * meter readings ka digit sum 10 hai", lottery-number paheliyan.
 * N 2 * 10^5 tak saadi ginti se jaancha gaya.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "../solutions/rnd.h"

static int dig[20], nd;
static long long memoA[20][200];
static long long memoB[20][11][2];

static long long sumS(int pos, int left, int tight)    /* position pos se aage digit sum 'left' wale numbers */
{
    if (left < 0) return 0;
    if (pos == nd) return left == 0;
    if (!tight && memoA[pos][left] >= 0) return memoA[pos][left];
    int lim = tight ? dig[pos] : 9;
    long long r = 0;
    for (int d = 0; d <= lim; d++) r += sumS(pos + 1, left - d, tight && d == lim);
    if (!tight) memoA[pos][left] = r;
    return r;
}

static long long noAdj(int pos, int prev, int started, int tight)   /* prev = 10 matlab "abhi koi nahi" */
{
    if (pos == nd) return 1;                           /* (0 ko bhi valid number ginta hai) */
    if (!tight && memoB[pos][prev][started] >= 0) return memoB[pos][prev][started];
    int lim = tight ? dig[pos] : 9;
    long long r = 0;
    for (int d = 0; d <= lim; d++) {
        if (started && d == prev) continue;            /* barabar padosi allowed nahi */
        int st = started || d != 0;
        r += noAdj(pos + 1, st ? d : 10, st, tight && d == lim);
    }
    if (!tight) memoB[pos][prev][started] = r;
    return r;
}

static void load(long long N) { char s[24]; snprintf(s, sizeof s, "%lld", N); nd = (int)strlen(s); for (int i = 0; i < nd; i++) dig[i] = s[i] - '0'; memset(memoA, -1, sizeof memoA); memset(memoB, -1, sizeof memoB); }
long long count_digit_sum(long long N, int S) { load(N); return sumS(0, S, 1); }
long long count_no_adjacent(long long N) { load(N); return noAdj(0, 10, 0, 1); }

int main(void)
{
    for (int it = 0; it < 300; it++) {
        long long N = rnd(0, 200000);
        int S = rnd(0, 30);
        long long a = 0, b = 0;
        for (long long x = 0; x <= N; x++) {
            int s = 0, ok = 1, prev = -1;
            char buf[24]; snprintf(buf, sizeof buf, "%lld", x);
            for (int i = 0; buf[i]; i++) { s += buf[i] - '0'; if (buf[i] - '0' == prev) ok = 0; prev = buf[i] - '0'; }
            a += s == S; b += ok;
        }
        assert(count_digit_sum(N, S) == a && count_no_adjacent(N) == b);
    }
    printf("numbers <= 10^18 with digit sum 50: %lld\n", count_digit_sum(1000000000000000000LL, 50));
    printf("numbers <= 10^18 with no equal neighbours: %lld\n", count_no_adjacent(1000000000000000000LL));
    printf("digit DP OK\n");
    return 0;
}
