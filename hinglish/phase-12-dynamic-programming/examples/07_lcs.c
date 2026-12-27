/* Example 07: Do strings ka LONGEST COMMON SUBSEQUENCE (prefixes par 2-D DP).
 *   "ABCBDAB", "BDCABA" -> 4   (jaise "BCBA")
 * STATE      L[i][j] = a[0..i) aur b[0..j) ki LCS lambai
 * TRANSITION a[i-1] == b[j-1] ? L[i-1][j-1] + 1 : max(L[i-1][j], L[i][j-1])
 * BASE       L[0][*] = L[*][0] = 0
 * L[m][n] se ulta chalkar ek LCS dobara banao. Agar sirf LAMBAI chahiye to do rows kaafi hain
 * (O(min(m, n)) memory).
 * Asli zindagi: `diff` / git badli lines dikhana (do files ki lines ka LCS),
 * DNA sequence comparison, plagiarism checks.
 * Chhoti string ke saare subsequences par brute force se jaancha gaya.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "../solutions/rnd.h"

#define MAXL 200
static int L[MAXL + 1][MAXL + 1];

int lcs(const char *a, const char *b, char *out)
{
    int m = (int)strlen(a), n = (int)strlen(b);
    for (int i = 0; i <= m; i++) for (int j = 0; j <= n; j++) {
        if (!i || !j) L[i][j] = 0;
        else if (a[i - 1] == b[j - 1]) L[i][j] = L[i - 1][j - 1] + 1;
        else L[i][j] = L[i - 1][j] > L[i][j - 1] ? L[i - 1][j] : L[i][j - 1];
    }
    int k = L[m][n];
    out[k] = '\0';
    for (int i = m, j = n; i && j; ) {                 /* ulta chalo */
        if (a[i - 1] == b[j - 1]) { out[--k] = a[i - 1]; i--; j--; }
        else if (L[i - 1][j] >= L[i][j - 1]) i--;
        else j--;
    }
    return L[m][n];
}

int lcs_two_rows(const char *a, const char *b)
{
    int m = (int)strlen(a), n = (int)strlen(b), prev[MAXL + 1] = {0}, cur[MAXL + 1] = {0};
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) cur[j] = a[i - 1] == b[j - 1] ? prev[j - 1] + 1 : (prev[j] > cur[j - 1] ? prev[j] : cur[j - 1]);
        memcpy(prev, cur, sizeof prev);
    }
    return prev[n];
}

static int is_subseq(const char *s, const char *t) { for (; *t; t++) if (*s == *t) s++; return !*s; }

int main(void)
{
    char out[MAXL + 1];
    assert(lcs("ABCBDAB", "BDCABA", out) == 4 && is_subseq(out, "ABCBDAB") && is_subseq(out, "BDCABA"));
    printf("LCS(ABCBDAB, BDCABA) = %s\n", out);
    char a[16], b[16], s[16];
    for (int it = 0; it < 2000; it++) {
        int m = rnd(0, 11), n = rnd(0, 11);
        for (int i = 0; i < m; i++) a[i] = (char)('a' + rnd(0, 2));
        for (int i = 0; i < n; i++) b[i] = (char)('a' + rnd(0, 2));
        a[m] = b[n] = '\0';
        int best = 0;
        for (int mask = 0; mask < (1 << m); mask++) {
            int k = 0;
            for (int i = 0; i < m; i++) if (mask >> i & 1) s[k++] = a[i];
            s[k] = '\0';
            if (k > best && is_subseq(s, b)) best = k;
        }
        int got = lcs(a, b, out);
        assert(got == best && lcs_two_rows(a, b) == best && (int)strlen(out) == best && is_subseq(out, a) && is_subseq(out, b));
    }
    printf("LCS OK\n");
    return 0;
}
