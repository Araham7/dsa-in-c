/* Problem 32: Count integers in [L, R] whose DIGIT SUM is divisible by K (K <= 100),
 *             with L, R up to 10^18.
 * Digit DP: count(N) = numbers in [0, N] with digit sum = 0 (mod K);
 *           answer = count(R) - count(L - 1).
 * State (position, digit sum mod K, tight). Memo only non-tight states.
 * The memo depends on N's LENGTH (positions) but not on its digits when not tight,
 * so we index it by "digits remaining" and reuse it across calls for the same K.
 * Checked against direct counting on small ranges.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

static int K, dig[20], nd;
static long long memo[20][100];                        /* [digits remaining][sum mod K] */

static long long go(int pos, int mod, int tight)
{
    if (pos == nd) return mod == 0;
    int remaining = nd - pos;
    if (!tight && memo[remaining][mod] >= 0) return memo[remaining][mod];
    long long r = 0;
    int lim = tight ? dig[pos] : 9;
    for (int d = 0; d <= lim; d++) r += go(pos + 1, (mod + d) % K, tight && d == lim);
    if (!tight) memo[remaining][mod] = r;
    return r;
}

static long long count_upto(long long N)
{
    if (N < 0) return 0;
    char s[24];
    snprintf(s, sizeof s, "%lld", N);
    nd = (int)strlen(s);
    for (int i = 0; i < nd; i++) dig[i] = s[i] - '0';
    return go(0, 0, 1);
}

long long count_range(long long L, long long R, int k)
{
    K = k;
    memset(memo, -1, sizeof memo);                     /* memo valid for this K */
    return count_upto(R) - count_upto(L - 1);
}

int main(void)
{
    assert(count_range(1, 20, 3) == 6);                /* 3 6 9 12 15 18 */
    for (int it = 0; it < 3000; it++) {
        long long L = rnd(0, 20000), R = L + rnd(0, 20000);
        int k = rnd(1, 30);
        long long want = 0;
        for (long long x = L; x <= R; x++) { long long t = x; int s = 0; while (t) { s += t % 10; t /= 10; } want += s % k == 0; }
        assert(count_range(L, R, k) == want);
    }
    printf("numbers in [1, 10^18] with digit sum divisible by 7: %lld\n", count_range(1, 1000000000000000000LL, 7));
    printf("p32 OK\n");
    return 0;
}
