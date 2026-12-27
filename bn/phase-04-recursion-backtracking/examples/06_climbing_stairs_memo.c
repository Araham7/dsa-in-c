/*
 * 06_climbing_stairs_memo.c
 * -------------------------
 * বিষয় : Tree recursion আর MEMOIZATION।
 *
 * একবারে 1 বা 2 ধাপ নিয়ে n ধাপ ওঠো। কত উপায়?
 *   ways(n) = ways(n - 1) + ways(n - 2)    (শেষ ধাপ 1 বা 2)
 *   ways(0) = 1 (আগেই সেখানে), ways(1) = 1
 *
 * সাধারণ recursion একই ways(k) বারবার গণনা করে -> সূচকীয়।
 * Memoization: প্রতিটি উত্তর প্রথমবার রেখে দাও; পরে আবার ব্যবহার করো -> O(n)।
 * (Phase 12 - Dynamic Programming - এই ভাবনার ওপর গড়া।)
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

long long memo[100];          /* -1 = এখনো গণনা হয়নি */
long long ways_memo(int n)
{
    calls++;
    if (n <= 1) return 1;
    if (memo[n] != -1) return memo[n];         /* আগেই জানা: O(1) */
    return memo[n] = ways_memo(n - 1) + ways_memo(n - 2);
}

int main(void)
{
    for (int n = 10; n <= 35; n += 5) {
        memset(memo, -1, sizeof memo);             /* সব বাইট 0xFF -> প্রতিটি ঘর -1 */
        long long c1, c2, a, b;
        calls = 0; a = ways_plain(n); c1 = calls;
        calls = 0; b = ways_memo(n);  c2 = calls;
        assert(a == b);
        printf("n=%2d ways=%9lld  plain calls=%10lld  memo calls=%3lld\n", n, a, c1, c2);
    }
    return 0;
}
