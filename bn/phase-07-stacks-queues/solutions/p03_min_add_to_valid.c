/* সমস্যা 03: Parentheses স্ট্রিং বৈধ করতে ন্যূনতম কতগুলো '(' বা ')' যোগ করতে হবে।
 *   "())" -> 1,  "(((" -> 3,  "()))((" -> 4
 * একটি counter 'open' দিয়ে stack অনুকরণ করো (এ পর্যন্ত অমিল '('):
 *   '(' -> open++;  ')' -> open > 0 হলে open-- নইলে need++ (একটি '(' যোগ করতে হবে)
 * উত্তর = need + open (প্রতিটি বাকি '('-এর একটি ')' লাগে)।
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

/* brute force: BFS-free যাচাই - ন্যূনতম যোগ = দৈর্ঘ্য বিয়োগ
   দীর্ঘতম সুষম SUBSEQUENCE-এর দ্বিগুণ; একটি ছোট DP দিয়ে বের করো */
int brute(const char *s, int n)
{
    static int dp[41][41];
    for (int len = 0; len <= n; len++)
        for (int i = 0; i + len <= n; i++) {
            int j = i + len;                             /* s[i..j) */
            if (len < 2) { dp[i][j] = 0; continue; }
            int best = dp[i + 1][j];                     /* s[i] বাদ দাও */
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
