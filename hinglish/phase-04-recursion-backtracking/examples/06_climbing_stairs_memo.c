/*
 * 06_climbing_stairs_memo.c
 * -------------------------
 * Topic : Tree recursion aur MEMOIZATION.
 *
 * Aap ek baar mein 1 ya 2 kadam lekar n seedhiyan chadhte ho. Kitne tareeke?
 *   ways(n) = ways(n - 1) + ways(n - 2)    (aakhri kadam 1 tha ya 2)
 *   ways(0) = 1 (pehle se wahan), ways(1) = 1
 *
 * Saadhaaran recursion same ways(k) baar-baar nikaalta hai -> exponential.
 * Memoization: har jawab pehli baar store karo; baad mein dobara use karo -> O(n).
 * (Phase 12 - Dynamic Programming - isi idea par bana hai.)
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

long long memo[100];          /* -1 = abhi nikaala nahi */
long long ways_memo(int n)
{
    calls++;
    if (n <= 1) return 1;
    if (memo[n] != -1) return memo[n];         /* pehle se pata: O(1) */
    return memo[n] = ways_memo(n - 1) + ways_memo(n - 2);
}

int main(void)
{
    for (int n = 10; n <= 35; n += 5) {
        memset(memo, -1, sizeof memo);             /* saare bytes 0xFF -> har entry -1 */
        long long c1, c2, a, b;
        calls = 0; a = ways_plain(n); c1 = calls;
        calls = 0; b = ways_memo(n);  c2 = calls;
        assert(a == b);
        printf("n=%2d ways=%9lld  plain calls=%10lld  memo calls=%3lld\n", n, a, c1, c2);
    }
    return 0;
}
