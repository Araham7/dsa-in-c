/* Example 01: Fibonacci four ways - the whole idea of DP in one example.
 *
 *   (a) plain recursion        fib(n) = fib(n-1) + fib(n-2)     O(phi^n) ~ O(1.618^n) calls
 *   (b) MEMOIZATION (top-down) same recursion, but remember every answer      O(n)
 *   (c) TABULATION (bottom-up) fill dp[0], dp[1], ... dp[n] in order          O(n)
 *   (d) SPACE-OPTIMISED        only the last two values are ever needed       O(1) memory
 * Why (a) is slow: fib(n-2) is computed inside fib(n-1) AND again directly -
 * OVERLAPPING SUBPROBLEMS. Remembering them is the whole trick.
 * Real life: a student who writes down the answer to every sub-question once, instead
 * of re-solving it every time it appears in a bigger question.
 * We count function calls to SEE the difference.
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
    if (memo[n] >= 0) return memo[n];                  /* already solved: reuse */
    return memo[n] = fib_memo(n - 1) + fib_memo(n - 2);
}

long long fib_table(int n)
{
    long long dp[100];
    dp[0] = 0; dp[1] = 1;
    for (int i = 2; i <= n; i++) dp[i] = dp[i - 1] + dp[i - 2];   /* smaller answers are ready */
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
