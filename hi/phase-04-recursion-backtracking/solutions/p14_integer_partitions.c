/* प्रश्न 14: n को धनात्मक पूर्णांकों के योग की तरह लिखने के तरीके, क्रम
 *             अनदेखा करके (पूर्णांक विभाजन)।  p(4) = 5: 4, 3+1, 2+2, 2+1+1, 1+1+1+1
 * m से बड़े न होने वाले हिस्सों से n के विभाजन गिनें:
 *   P(n, m) = P(n - m, m)   (आकार m का कम से कम एक हिस्सा इस्तेमाल करें)
 *           + P(n, m - 1)   (आकार m का कोई हिस्सा नहीं)
 *   P(0, m) = 1, n > 0 के लिए P(n, 0) = 0, अगर m > n तो P(n, m) = P(n, n)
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
