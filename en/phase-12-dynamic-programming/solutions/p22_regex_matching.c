/* Problem 22: Regular expression matching with '.' (any one char) and 'x*' (ZERO or
 *             more of the PRECEDING element). Whole-string match.
 *   "aa" ~ "a*" yes;  "ab" ~ ".*" yes;  "aab" ~ "c*a*b" yes;  "mississippi" ~ "mis*is*p*." no
 * dp[i][j] = s[0..i) matches p[0..j)
 *   p[j-1] == '*':  dp[i][j-2]                                  (use "x*" zero times)
 *                   || (first(i, j-2) && dp[i-1][j])           (one more x)
 *   else:           first(i, j-1) && dp[i-1][j-1]
 * where first(i, k) = i > 0 && (p[k] == '.' || p[k] == s[i-1]).
 * Note the difference from wildcards: '*' attaches to the character BEFORE it.
 * Checked against brute-force recursion.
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
        for (int k = rnd(0, 5); k > 0; k--) {          /* valid patterns: a '*' always follows a char or '.' */
            p[n++] = rnd(0, 4) == 0 ? '.' : (char)('a' + rnd(0, 2));
            if (rnd(0, 1)) p[n++] = '*';
        }
        p[n] = '\0';
        assert(regex_match(s, p) == brute(s, p));
    }
    printf("p22 OK\n");
    return 0;
}
