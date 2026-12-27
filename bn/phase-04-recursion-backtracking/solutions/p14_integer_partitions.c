/* সমস্যা 14: n-কে ধনাত্মক পূর্ণসংখ্যার যোগফল হিসেবে লেখার উপায়, ক্রম
 *             উপেক্ষা করে (পূর্ণসংখ্যা বিভাজন)।  p(4) = 5: 4, 3+1, 2+2, 2+1+1, 1+1+1+1
 * m-এর বড় নয় এমন অংশ দিয়ে n-এর বিভাজন গোনো:
 *   P(n, m) = P(n - m, m)   (আকার m-এর অন্তত একটি অংশ ব্যবহার করো)
 *           + P(n, m - 1)   (আকার m-এর কোনো অংশ নয়)
 *   P(0, m) = 1, n > 0-এ P(n, 0) = 0, m > n হলে P(n, m) = P(n, n)
 * Memoized। p(100) = 190569292।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

#define MAXN 201
static long long memo[MAXN][MAXN];

long long P(int n, int m)
{
    if (n == 0) return 1;
    if (m == 0) return 0;
    if (m > n) return P(n, n);
    if (memo[n][m] >= 0) return memo[n][m];
    return memo[n][m] = P(n - m, m) + P(n, m - 1);
}

int main(void)
{
    memset(memo, -1, sizeof memo);
    long long first[] = {1, 1, 2, 3, 5, 7, 11, 15, 22, 30, 42};
    for (int n = 0; n <= 10; n++) assert(P(n, n) == first[n]);
    assert(P(100, 100) == 190569292LL);
    printf("p(100) = %lld, p(200) = %lld\np14 OK\n", P(100, 100), P(200, 200));
    return 0;
}
