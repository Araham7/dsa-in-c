/* प्रश्न 32: [L, R] में वे integers गिनें जिनका DIGIT SUM K से divisible हो (K <= 100),
 *             L, R 10^18 तक।
 * Digit DP: count(N) = [0, N] में digit sum = 0 (mod K) वाली संख्याएँ;
 *           उत्तर = count(R) - count(L - 1)।
 * State (position, digit sum mod K, tight)। Memo सिर्फ़ non-tight states।
 * Memo N की लंबाई (positions) पर निर्भर करता है पर tight न होने पर उसके अंकों पर नहीं,
 * इसलिए हम उसे "बचे अंक" से index करते हैं और समान K के लिए calls में दोबारा इस्तेमाल करते हैं।
 * छोटी ranges पर सीधी गिनती से जाँचा गया।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

static int K, dig[20], nd;
static long long memo[20][100];                        /* [बचे अंक][sum mod K] */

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
    memset(memo, -1, sizeof memo);                     /* इस K के लिए memo valid */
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
