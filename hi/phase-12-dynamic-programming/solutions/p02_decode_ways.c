/* प्रश्न 02: Decode ways। अक्षरों A=1 ... Z=26 का message अंकों में encode किया गया।
 *             Digit string को कितने तरीकों से decode किया जा सकता है?
 *   "12" -> 2 (AB, L);  "226" -> 3;  "06" -> 0 (code 0 से शुरू नहीं हो सकता)
 * dp[i] = पहले i अंकों को decode करने के तरीके
 *   + dp[i-1] अगर s[i-1] '1'..'9' है                 (एक-अंक अक्षर)
 *   + dp[i-2] अगर s[i-2..i-1] "10".."26" है          (दो-अंक अक्षर)
 * dp[0] = 1 (ख़ाली prefix)। लंबे inputs के लिए mod 1e9+7।
 * Brute-force recursion से जाँचा गया।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

#define MOD 1000000007LL

long long decode(const char *s)
{
    int n = (int)strlen(s);
    long long p2 = 0, p1 = 1;                          /* dp[i-2], dp[i-1]; dp[0] = 1 */
    for (int i = 1; i <= n; i++) {
        long long cur = 0;
        if (s[i - 1] != '0') cur = p1;
        if (i >= 2) { int two = (s[i - 2] - '0') * 10 + (s[i - 1] - '0'); if (s[i - 2] != '0' && two <= 26) cur = (cur + p2) % MOD; }
        p2 = p1; p1 = cur;
    }
    return p1;
}

static long long brute(const char *s)
{
    if (!*s) return 1;
    if (*s == '0') return 0;
    long long r = brute(s + 1);
    if (s[1] && (s[0] - '0') * 10 + (s[1] - '0') <= 26) r += brute(s + 2);
    return r;
}

int main(void)
{
    assert(decode("12") == 2 && decode("226") == 3 && decode("06") == 0 && decode("10") == 1 && decode("") == 1);
    char s[30];
    for (int it = 0; it < 20000; it++) {
        int n = rnd(0, 22);
        for (int i = 0; i < n; i++) s[i] = (char)('0' + (rnd(0, 3) ? rnd(1, 2) : rnd(0, 9)));
        s[n] = '\0';
        assert(decode(s) == brute(s));
    }
    printf("p02 OK\n");
    return 0;
}
