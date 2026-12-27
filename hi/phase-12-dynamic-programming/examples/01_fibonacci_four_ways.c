/* उदाहरण 01: Fibonacci चार तरीकों से - एक उदाहरण में DP का पूरा विचार।
 *
 *   (a) सादा recursion          fib(n) = fib(n-1) + fib(n-2)     O(phi^n) ~ O(1.618^n) calls
 *   (b) MEMOIZATION (top-down) वही recursion, पर हर उत्तर याद रखें      O(n)
 *   (c) TABULATION (bottom-up) dp[0], dp[1], ... dp[n] क्रम से भरें          O(n)
 *   (d) SPACE-OPTIMISED        सिर्फ़ आख़िरी दो मानों की ही ज़रूरत होती है       O(1) मेमोरी
 * (a) धीमा क्यों है: fib(n-2) fib(n-1) के अंदर निकलता है और फिर सीधे भी -
 * OVERLAPPING SUBPROBLEMS। उन्हें याद रखना ही पूरी trick है।
 * असल ज़िंदगी: एक छात्र जो हर sub-question का उत्तर एक बार लिख लेता है, बजाय
 * हर बार बड़े सवाल में आने पर उसे दोबारा हल करने के।
 * अंतर देखने के लिए हम function calls गिनते हैं।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

static long long calls;

long long fib_naive(int n) { calls++; return n < 2 ? n : fib_naive(n - 1) + fib_naive(n - 2); }

static long long memo[100];
long long fib_memo(int n)
{
    calls++;
    if (n < 2) return n;
    if (memo[n] >= 0) return memo[n];                  /* पहले से हल: दोबारा इस्तेमाल करें */
    return memo[n] = fib_memo(n - 1) + fib_memo(n - 2);
}

long long fib_table(int n)
{
    long long dp[100];
    dp[0] = 0; dp[1] = 1;
    for (int i = 2; i <= n; i++) dp[i] = dp[i - 1] + dp[i - 2];   /* छोटे उत्तर तैयार हैं */
    return dp[n];
}

long long fib_o1(int n)
{
    long long a = 0, b = 1;                            /* fib(i), fib(i+1) */
    for (int i = 0; i < n; i++) { long long c = a + b; a = b; b = c; }
    return a;
}

int main(void)
{
    int n = 32;
    calls = 0;
    long long a = fib_naive(n);
    printf("fib(%d) = %lld  naive recursion: %lld calls\n", n, a, calls);
    memset(memo, -1, sizeof memo);
    calls = 0;
    long long b = fib_memo(n);
    printf("fib(%d) = %lld  memoization:     %lld calls\n", n, b, calls);
    assert(a == b && b == fib_table(n) && b == fib_o1(n));
    for (int i = 0; i <= 90; i++) { memset(memo, -1, sizeof memo); assert(fib_memo(i) == fib_table(i) && fib_table(i) == fib_o1(i)); }
    printf("fib(90) = %lld  (tabulation, instant)\n", fib_table(90));
    return 0;
}
