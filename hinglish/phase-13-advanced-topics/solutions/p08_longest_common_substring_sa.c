/* Problem 08: Suffix array se do strings ka longest common SUBSTRING.
 * a + '#' + b ka SA banao ('#' har letter se chhota hai aur ek baar aata hai).
 * Jawab ALAG strings mein shuru hone wale do PADOSI suffixes ke beech sabse bada LCP hai.
 * ('#' kisi bhi common prefix ko a aur b ke beech paar karne se rokta hai.)
 * O((n + m) log^2) - Phase 12 ke O(nm) DP se compare karo.
 * DP se jaancha gaya.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "sa.h"
#include "rnd.h"

int lcs_substring(const char *a, const char *b)
{
    int n = (int)strlen(a), m = (int)strlen(b), N = n + m + 1, sa[4002], lcp[4002], best = 0;
    char s[4002];
    memcpy(s, a, n); s[n] = '#'; memcpy(s + n + 1, b, m); s[N] = '\0';
    sa_build(s, N, sa); lcp_build(s, N, sa, lcp);
    for (int i = 1; i < N; i++) {
        int x = sa[i - 1] < n, y = sa[i] < n;          /* har suffix kis string mein shuru hota hai */
        if (sa[i - 1] == n || sa[i] == n) continue;    /* '#' par shuru hone wala suffix */
        if (x != y && lcp[i] > best) best = lcp[i];
    }
    return best;
}

int main(void)
{
    assert(lcs_substring("ABABC", "BABCA") == 4 && lcs_substring("abc", "xyz") == 0);
    char a[200], b[200];
    static int dp[201][201];
    for (int it = 0; it < 1000; it++) {
        int n = rnd(0, 150), m = rnd(0, 150), best = 0;
        for (int i = 0; i < n; i++) a[i] = (char)('a' + rnd(0, 2));
        for (int i = 0; i < m; i++) b[i] = (char)('a' + rnd(0, 2));
        a[n] = b[m] = '\0';
        for (int i = 1; i <= n; i++) for (int j = 1; j <= m; j++) { dp[i][j] = a[i - 1] == b[j - 1] ? dp[i - 1][j - 1] + 1 : 0; if (dp[i][j] > best) best = dp[i][j]; }
        assert(lcs_substring(a, b) == best);
    }
    printf("p08 OK\n");
    return 0;
}
