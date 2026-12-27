/* Problem 20: Is s3 an INTERLEAVING of s1 and s2 (all characters of both, each
 *             string's order kept)?   "aabcc" + "dbbca" -> "aadbbcbcac" yes, "aadbbbaccc" no
 * dp[i][j] = can s3[0..i+j) be formed from s1[0..i) and s2[0..j)?
 *   = (dp[i-1][j] && s1[i-1] == s3[i+j-1]) || (dp[i][j-1] && s2[j-1] == s3[i+j-1])
 * Greedy fails when both strings offer the same next character - DP tries both.
 * Checked against brute-force recursion.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

int interleave(const char *a, const char *b, const char *c)
{
    int m = (int)strlen(a), n = (int)strlen(b);
    if ((int)strlen(c) != m + n) return 0;
    char dp[40][40];
    for (int i = 0; i <= m; i++) for (int j = 0; j <= n; j++) {
        if (!i && !j) { dp[i][j] = 1; continue; }
        dp[i][j] = (i && dp[i - 1][j] && a[i - 1] == c[i + j - 1]) || (j && dp[i][j - 1] && b[j - 1] == c[i + j - 1]);
    }
    return dp[m][n];
}

static int brute(const char *a, const char *b, const char *c)
{
    if (!*c) return !*a && !*b;
    return (*a && *a == *c && brute(a + 1, b, c + 1)) || (*b && *b == *c && brute(a, b + 1, c + 1));
}

int main(void)
{
    assert(interleave("aabcc", "dbbca", "aadbbcbcac") && !interleave("aabcc", "dbbca", "aadbbbaccc") && interleave("", "", ""));
    char a[12], b[12], c[24];
    for (int it = 0; it < 20000; it++) {
        int m = rnd(0, 8), n = rnd(0, 8);
        for (int i = 0; i < m; i++) a[i] = (char)('a' + rnd(0, 1));
        for (int i = 0; i < n; i++) b[i] = (char)('a' + rnd(0, 1));
        a[m] = b[n] = '\0';
        int i = 0, j = 0, k = 0;                       /* build a real interleaving, then maybe disturb it */
        while (i < m || j < n) c[k++] = (j >= n || (i < m && rnd(0, 1))) ? a[i++] : b[j++];
        c[k] = '\0';
        if (k && rnd(0, 1)) { int q = rnd(0, k - 1); c[q] = c[q] == 'a' ? 'b' : 'a'; }   /* flip one letter */
        assert(interleave(a, b, c) == brute(a, b, c));
    }
    printf("p20 OK\n");
    return 0;
}
