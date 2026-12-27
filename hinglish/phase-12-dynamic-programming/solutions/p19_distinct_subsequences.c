/* Problem 19: t s ke SUBSEQUENCE ki tarah kitne tareekon se aata hai?
 *   s = "rabbbit", t = "rabbit" -> 3;   s = "babgbag", t = "bag" -> 5
 * dp[i][j] = s[0..i) mein t[0..j) ke aane ke tareeke
 *   = dp[i-1][j]                                   (s[i-1] use mat karo)
 *   + (s[i-1] == t[j-1] ? dp[i-1][j-1] : 0)        (t[j-1] ke liye s[i-1] use karo)
 * dp[i][0] = 1 (khaali t ek baar aata hai). Ek row, j NEECHE ki taraf.
 * s ke saare index subsets par brute force se jaancha gaya.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

long long num_distinct(const char *s, const char *t)
{
    int m = (int)strlen(s), n = (int)strlen(t);
    long long dp[64] = {0};
    dp[0] = 1;
    for (int i = 1; i <= m; i++) for (int j = n; j >= 1; j--) if (s[i - 1] == t[j - 1]) dp[j] += dp[j - 1];
    return dp[n];
}

int main(void)
{
    assert(num_distinct("rabbbit", "rabbit") == 3 && num_distinct("babgbag", "bag") == 5);
    char s[16], t[6];
    for (int it = 0; it < 2000; it++) {
        int m = rnd(0, 13), n = rnd(0, 4);
        for (int i = 0; i < m; i++) s[i] = (char)('a' + rnd(0, 1));
        for (int i = 0; i < n; i++) t[i] = (char)('a' + rnd(0, 1));
        s[m] = t[n] = '\0';
        long long want = 0;
        for (int mask = 0; mask < (1 << m); mask++) {
            if (__builtin_popcount(mask) != n) continue;
            int k = 0, ok = 1;
            for (int i = 0; i < m && ok; i++) if (mask >> i & 1) { if (s[i] != t[k]) ok = 0; k++; }
            want += ok;
        }
        assert(num_distinct(s, t) == want);
    }
    printf("p19 OK\n");
    return 0;
}
