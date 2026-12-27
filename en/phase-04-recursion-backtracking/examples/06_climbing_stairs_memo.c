/*
 * 06_climbing_stairs_memo.c
 * -------------------------
 * Topic : Tree recursion and MEMOIZATION.
 *
 * You climb n stairs taking 1 or 2 steps at a time. How many ways?
 *   ways(n) = ways(n - 1) + ways(n - 2)    (last step was 1 or was 2)
 *   ways(0) = 1 (already there), ways(1) = 1
 *
 * Plain recursion recomputes the same ways(k) again and again -> exponential.
 * Memoization: store each answer the first time; reuse it afterwards -> O(n).
 * (Phase 12 - Dynamic Programming - is built on this idea.)
 */

#include <stdio.h>
#include <string.h>
#include <assert.h>

static long long calls;

long long ways_plain(int n)
{
    calls++;
    if (n <= 1) return 1;
    return ways_plain(n - 1) + ways_plain(n - 2);
}

long long memo[100];          /* -1 = not computed yet */
long long ways_memo(int n)
{
    calls++;
    if (n <= 1) return 1;
    if (memo[n] != -1) return memo[n];         /* already known: O(1) */
    return memo[n] = ways_memo(n - 1) + ways_memo(n - 2);
}

int main(void)
{
    for (int n = 10; n <= 35; n += 5) {
        memset(memo, -1, sizeof memo);             /* all bytes 0xFF -> every entry -1 */
        long long c1, c2, a, b;
        calls = 0; a = ways_plain(n); c1 = calls;
        calls = 0; b = ways_memo(n);  c2 = calls;
        assert(a == b);
        printf("n=%2d ways=%9lld  plain calls=%10lld  memo calls=%3lld\n", n, a, c1, c2);
    }
    return 0;
}
