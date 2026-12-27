/* Problem 21: Wildcard matching: '?' kisi bhi ek character se match karta hai, '*' KOI BHI
 *             sequence (khaali samet). Kya pattern POORE text se match karta hai?
 *   "adceb" ~ "*a*b" haan;  "acdcb" ~ "a*c?b" nahi
 * dp[i][j] = text[0..i) pattern[0..j) se match karta hai
 *   p[j-1] == '*' : dp[i][j-1] (star khaali se match) || dp[i-1][j] (star text[i-1] kha jaata hai)
 *   p[j-1] == '?' ya barabar char : dp[i-1][j-1]
 * dp[0][j] = true sirf jab tak pattern saara '*' hai.
 * Brute-force recursion se jaancha gaya.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

int wild(const char *s, const char *p)
{
    int m = (int)strlen(s), n = (int)strlen(p);
    char dp[40][40];
    dp[0][0] = 1;
    for (int j = 1; j <= n; j++) dp[0][j] = dp[0][j - 1] && p[j - 1] == '*';
    for (int i = 1; i <= m; i++) {
        dp[i][0] = 0;
        for (int j = 1; j <= n; j++) {
            if (p[j - 1] == '*') dp[i][j] = dp[i][j - 1] || dp[i - 1][j];
            else dp[i][j] = dp[i - 1][j - 1] && (p[j - 1] == '?' || p[j - 1] == s[i - 1]);
        }
    }
    return dp[m][n];
}

static int brute(const char *s, const char *p)
{
    if (!*p) return !*s;
    if (*p == '*') return brute(s, p + 1) || (*s && brute(s + 1, p));
    return *s && (*p == '?' || *p == *s) && brute(s + 1, p + 1);
}

int main(void)
{
    assert(wild("adceb", "*a*b") && !wild("acdcb", "a*c?b") && !wild("aa", "a") && wild("aa", "*") && wild("", "***"));
    char s[16], p[12];
    for (int it = 0; it < 30000; it++) {
        int m = rnd(0, 10), n = rnd(0, 8);
        for (int i = 0; i < m; i++) s[i] = (char)('a' + rnd(0, 1));
        for (int j = 0; j < n; j++) { int r = rnd(0, 5); p[j] = r == 0 ? '*' : r == 1 ? '?' : (char)('a' + rnd(0, 1)); }
        s[m] = p[n] = '\0';
        assert(wild(s, p) == brute(s, p));
    }
    printf("p21 OK\n");
    return 0;
}
