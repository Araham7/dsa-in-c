/* Problem 03: Parentheses string ko valid banaane ke liye kam se kam kitne '(' ya ')' JODNE hain.
 *   "())" -> 1,  "(((" -> 3,  "()))((" -> 4
 * Stack ki nakal ek counter 'open' se karo (ab tak bina match '('):
 *   '(' -> open++;  ')' -> agar open > 0 to open-- warna need++ (ek '(' jodna padega)
 * Jawab = need + open (har bache '(' ko ek ')' chahiye).
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

int min_add(const char *s)
{
    int open = 0, need = 0;
    for (; *s; s++) {
        if (*s == '(') open++;
        else if (open) open--;
        else need++;
    }
    return need + open;
}

/* brute force: BFS-free check - kam se kam additions = length minus
   sabse lambe balanced SUBSEQUENCE ka dugna; use ek chhote DP se nikaalo */
int brute(const char *s, int n)
{
    static int dp[41][41];
    for (int len = 0; len <= n; len++)
        for (int i = 0; i + len <= n; i++) {
            int j = i + len;                             /* s[i..j) */
            if (len < 2) { dp[i][j] = 0; continue; }
            int best = dp[i + 1][j];                     /* s[i] chhodo */
            if (s[i] == '(')
                for (int k = i + 1; k < j; k++)
                    if (s[k] == ')') { int v = 2 + dp[i + 1][k] + dp[k + 1][j]; if (v > best) best = v; }
            dp[i][j] = best;
        }
    return n - dp[0][n];
}

int main(void)
{
    assert(min_add("())") == 1 && min_add("(((") == 3 && min_add("()))((") == 4 && min_add("") == 0);
    char s[41];
    for (int t = 0; t < 3000; t++) {
        int n = rnd(0, 30);
        for (int i = 0; i < n; i++) s[i] = rnd(0, 1) ? '(' : ')';
        s[n] = '\0';
        assert(min_add(s) == brute(s, n));
    }
    printf("p03 OK\n");
    return 0;
}
