/*
 * 08_recursion_counting.c
 * -----------------------
 * Topic : Time complexity of RECURSIVE code, by counting calls.
 *
 * Naive Fibonacci:  fib(n) = fib(n-1) + fib(n-2)
 *   Recurrence T(n) = T(n-1) + T(n-2) + O(1)  ->  exponential, about 1.618^n
 *
 *                  fib(5)
 *               /         \
 *           fib(4)        fib(3)          <- fib(3) computed TWICE
 *          /     \        /    \
 *      fib(3)  fib(2)  fib(2) fib(1)      <- fib(2) computed THREE times
 *       ...
 * Memoization (store answers) makes each fib(k) computed once -> O(n).
 * Phase 12 (DP) is built on exactly this idea.
 */

#include <stdio.h>
#include <assert.h>

static long long calls;

long long fib_naive(int n)
{
    calls++;
    if (n < 2) return n;
    return fib_naive(n - 1) + fib_naive(n - 2);
}

static long long memo[100];   /* memo[k] = 0 means "not computed yet" (except k=0) */
long long fib_memo(int n)
{
    calls++;
    if (n < 2) return n;
    if (memo[n] != 0) return memo[n];            /* reuse stored answer */
    return memo[n] = fib_memo(n - 1) + fib_memo(n - 2);
}

long long fib_iter(int n)                        /* O(n) time, O(1) space */
{
    long long a = 0, b = 1;
    for (int i = 0; i < n; i++) {
        long long t = a + b;
        a = b;
        b = t;
    }
    return a;
}

int main(void)
{
    printf("%4s %14s %16s %12s\n", "n", "fib(n)", "naive calls", "memo calls");
    for (int n = 5; n <= 30; n += 5) {
        for (int i = 0; i < 100; i++) memo[i] = 0;   /* reset memo table */
        long long naive_calls, memo_calls, v;
        calls = 0; v = fib_naive(n); naive_calls = calls;
        calls = 0; assert(fib_memo(n) == v); memo_calls = calls;
        assert(fib_iter(n) == v);
        printf("%4d %14lld %16lld %12lld\n", n, v, naive_calls, memo_calls);
    }
    printf("\nNaive calls grow ~1.618x per +1 in n (exponential).\n");
    printf("Memo calls grow by ~2 per +1 in n (linear).\n");
    return 0;
}
