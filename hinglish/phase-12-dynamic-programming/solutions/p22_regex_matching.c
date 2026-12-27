/* Problem 22: '.' (koi bhi ek char) aur 'x*' (PICHHLE element ke ZERO ya
 *             zyada) ke saath regular expression matching. Poori string ka match.
 *   "aa" ~ "a*" haan;  "ab" ~ ".*" haan;  "aab" ~ "c*a*b" haan;  "mississippi" ~ "mis*is*p*." nahi
 * dp[i][j] = s[0..i) p[0..j) se match karta hai
 *   p[j-1] == '*':  dp[i][j-2]                                  ("x*" zero baar use karo)
 *                   || (first(i, j-2) && dp[i-1][j])           (ek aur x)
 *   warna:          first(i, j-1) && dp[i-1][j-1]
 * jahan first(i, k) = i > 0 && (p[k] == '.' || p[k] == s[i-1]).
 * Wildcards se antar dekho: '*' apne PEHLE wale character se judta hai.
 * Brute-force recursion se jaancha gaya.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

int regex_match(const char *s, const char *p)
{
    int m = (int)strlen(s), n = (int)strlen(p);
    char dp[40][40];
    for (int i = 0; i <= m; i++) for (int j = 0; j <= n; j++) {
        if (!j) { dp[i][j] = !i; continue; }
        if (p[j - 1] == '*') {
            int once = i > 0 && (p[j - 2] == '.' || p[j - 2] == s[i - 1]) && dp[i - 1][j];
            dp[i][j] = dp[i][j - 2] || once;
        } else dp[i][j] = i > 0 && (p[j - 1] == '.' || p[j - 1] == s[i - 1]) && dp[i - 1][j - 1];
    }
    return dp[m][n];
}

static int brute(const char *s, const char *p)
{
    if (!*p) return !*s;
    int first = *s && (*p == '.' || *p == *s);
    if (p[1] == '*') return brute(s, p + 2) || (first && brute(s + 1, p));
    return first && brute(s + 1, p + 1);
}

int main(void)
{
    assert(regex_match("aa", "a*") && regex_match("ab", ".*") && regex_match("aab", "c*a*b") && !regex_match("mississippi", "mis*is*p*.") && !regex_match("aa", "a"));
    char s[16], p[16];
    for (int it = 0; it < 30000; it++) {
        int m = rnd(0, 10), n = 0;
        for (int i = 0; i < m; i++) s[i] = (char)('a' + rnd(0, 2));
        s[m] = '\0';
        for (int k = rnd(0, 5); k > 0; k--) {          /* valid patterns: '*' hamesha ek char ya '.' ke baad aata hai */
            p[n++] = rnd(0, 4) == 0 ? '.' : (char)('a' + rnd(0, 2));
            if (rnd(0, 1)) p[n++] = '*';
        }
        p[n] = '\0';
        assert(regex_match(s, p) == brute(s, p));
    }
    printf("p22 OK\n");
    return 0;
}
