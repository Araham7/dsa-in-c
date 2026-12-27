/* Example 11: INTERVAL DP - matrix chain multiplication.
 *
 * Matrices A1 (p0 x p1), A2 (p1 x p2), ..., An. Multiplying (p x q)(q x r) costs
 * p*q*r. The ORDER of multiplication (where to put brackets) changes the total cost
 * hugely, the result stays the same.
 * STATE      m[i][j] = cheapest cost to multiply A_i .. A_j
 * TRANSITION m[i][j] = min over split k (i <= k < j) of
 *                      m[i][k] + m[k+1][j] + p[i-1] * p[k] * p[j]
 * ORDER      by interval LENGTH (short intervals first) - each depends on shorter ones
 * O(n^3). Print the optimal parenthesisation from the split table.
 * Interval DP pattern: "best way to process the range [i, j] by choosing where to
 * split / what to do last". Burst balloons, min cost to cut a stick, optimal BST,
 * palindrome partitioning all look like this.
 * Checked against brute force over all bracketings (Catalan many).
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "../solutions/rnd.h"

#define MAXN 12
static long long m[MAXN + 1][MAXN + 1];
static int split[MAXN + 1][MAXN + 1];

long long chain(const int *p, int n)                   /* p[0..n] */
{
    for (int i = 1; i <= n; i++) m[i][i] = 0;
    for (int len = 2; len <= n; len++)
        for (int i = 1; i + len - 1 <= n; i++) {
            int j = i + len - 1;
            m[i][j] = -1;
            for (int k = i; k < j; k++) {
                long long c = m[i][k] + m[k + 1][j] + (long long)p[i - 1] * p[k] * p[j];
                if (m[i][j] < 0 || c < m[i][j]) { m[i][j] = c; split[i][j] = k; }
            }
        }
    return m[1][n];
}

static void brackets(int i, int j, char *out)
{
    if (i == j) { sprintf(out + strlen(out), "A%d", i); return; }
    strcat(out, "(");
    brackets(i, split[i][j], out);
    brackets(split[i][j] + 1, j, out);
    strcat(out, ")");
}

static long long brute(const int *p, int i, int j)
{
    if (i == j) return 0;
    long long best = -1;
    for (int k = i; k < j; k++) { long long c = brute(p, i, k) + brute(p, k + 1, j) + (long long)p[i - 1] * p[k] * p[j]; if (best < 0 || c < best) best = c; }
    return best;
}

int main(void)
{
    int p[] = {10, 30, 5, 60};                         /* A1 10x30, A2 30x5, A3 5x60 */
    char out[128] = "";
    long long c = chain(p, 3);
    brackets(1, 3, out);
    printf("best order %s costs %lld (the other order costs %lld)\n", out, c, 30LL * 5 * 60 + 10LL * 30 * 60);
    assert(c == 4500);
    int q[MAXN + 1];
    for (int it = 0; it < 1000; it++) {
        int n = rnd(1, 9);
        for (int i = 0; i <= n; i++) q[i] = rnd(1, 30);
        assert(chain(q, n) == brute(q, 1, n));
    }
    printf("matrix chain OK\n");
    return 0;
}
