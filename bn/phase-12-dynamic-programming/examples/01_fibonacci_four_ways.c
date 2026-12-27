/* উদাহরণ 01: Fibonacci চার উপায়ে - একটি উদাহরণে DP-র পুরো ভাবনা।
 *
 *   (a) সাধারণ recursion          fib(n) = fib(n-1) + fib(n-2)     O(phi^n) ~ O(1.618^n) call
 *   (b) MEMOIZATION (top-down) একই recursion, কিন্তু প্রতিটি উত্তর মনে রাখো      O(n)
 *   (c) TABULATION (bottom-up) dp[0], dp[1], ... dp[n] ক্রমে ভরো          O(n)
 *   (d) SPACE-OPTIMISED        শুধু শেষ দুটি মানই লাগে       O(1) মেমরি
 * (a) কেন ধীর: fib(n-2) fib(n-1)-এর ভেতরে বের হয় আর আবার সরাসরিও -
 * OVERLAPPING SUBPROBLEMS। সেগুলো মনে রাখাই পুরো কৌশল।
 * বাস্তব জীবন: একজন ছাত্র যে প্রতিটি sub-question-এর উত্তর একবার লিখে রাখে, বদলে
 * প্রতিবার বড় প্রশ্নে এলে আবার সমাধান না করে।
 * পার্থক্য দেখতে আমরা function call গুনি।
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
    if (memo[n] >= 0) return memo[n];                  /* আগেই সমাধান: পুনর্ব্যবহার করো */
    return memo[n] = fib_memo(n - 1) + fib_memo(n - 2);
}

long long fib_table(int n)
{
    long long dp[100];
    dp[0] = 0; dp[1] = 1;
    for (int i = 2; i <= n; i++) dp[i] = dp[i - 1] + dp[i - 2];   /* ছোট উত্তর প্রস্তুত */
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
