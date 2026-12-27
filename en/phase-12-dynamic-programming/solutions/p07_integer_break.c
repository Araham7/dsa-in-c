/* Problem 07: Break n (>= 2) into at least TWO positive integers to MAXIMISE their
 *             product.   10 -> 36 (3+3+4)
 * dp[i] = max over j in 1..i-1 of  max(j, dp[j]) * max(i - j, dp[i - j])
 *   (each part is either kept whole or broken further)
 * Greedy math fact (checked): use as many 3s as possible, never a 1, replace 3+1 by 2+2.
 * Checked against brute force over all partitions for n <= 30.
 */
#include <stdio.h>
#include <assert.h>

long long integer_break(int n)
{
    long long dp[70];
    dp[1] = 1;
    for (int i = 2; i <= n; i++) {
        dp[i] = 0;
        for (int j = 1; j < i; j++) {
            long long a = j > dp[j] ? j : dp[j], b = (i - j) > dp[i - j] ? (i - j) : dp[i - j];
            if (a * b > dp[i]) dp[i] = a * b;
        }
    }
    return dp[n];
}

static long long threes(int n) { if (n == 2) return 1; if (n == 3) return 2; long long p = 1; while (n > 4) { p *= 3; n -= 3; } return p * n; }
static long long brute(int left, int min_part, int parts) { if (left == 0) return parts >= 2 ? 1 : 0; long long best = 0; for (int p = min_part; p <= left; p++) { long long r = brute(left - p, p, parts + 1); if (r && p * r > best) best = p * r; } return best; }

int main(void)
{
    assert(integer_break(2) == 1 && integer_break(10) == 36);
    for (int n = 2; n <= 30; n++) assert(integer_break(n) == brute(n, 1, 0));
    for (int n = 2; n <= 60; n++) assert(integer_break(n) == threes(n));
    printf("p07 OK\n");
    return 0;
}
