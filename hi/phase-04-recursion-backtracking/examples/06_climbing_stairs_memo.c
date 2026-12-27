/*
 * 06_climbing_stairs_memo.c
 * -------------------------
 * विषय : Tree recursion और MEMOIZATION।
 *
 * आप एक बार में 1 या 2 कदम लेकर n सीढ़ियाँ चढ़ते हैं। कितने तरीके?
 *   ways(n) = ways(n - 1) + ways(n - 2)    (आख़िरी कदम 1 था या 2)
 *   ways(0) = 1 (पहले से वहाँ), ways(1) = 1
 *
 * साधारण recursion वही ways(k) बार-बार निकालता है -> घातांकी।
 * Memoization: हर उत्तर पहली बार सहेजें; बाद में दोबारा इस्तेमाल करें -> O(n)।
 * (Phase 12 - Dynamic Programming - इसी विचार पर बना है।)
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

long long memo[100];          /* -1 = अभी निकाला नहीं */
long long ways_memo(int n)
{
    calls++;
    if (n <= 1) return 1;
    if (memo[n] != -1) return memo[n];         /* पहले से पता: O(1) */
    return memo[n] = ways_memo(n - 1) + ways_memo(n - 2);
}

int main(void)
{
    for (int n = 10; n <= 35; n += 5) {
        memset(memo, -1, sizeof memo);             /* सभी बाइट 0xFF -> हर प्रविष्टि -1 */
        long long c1, c2, a, b;
        calls = 0; a = ways_plain(n); c1 = calls;
        calls = 0; b = ways_memo(n);  c2 = calls;
        assert(a == b);
        printf("n=%2d ways=%9lld  plain calls=%10lld  memo calls=%3lld\n", n, a, c1, c2);
    }
    return 0;
}
