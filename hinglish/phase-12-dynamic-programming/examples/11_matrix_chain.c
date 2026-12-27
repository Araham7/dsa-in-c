/* Example 11: INTERVAL DP - matrix chain multiplication.
 *
 * Matrices A1 (p0 x p1), A2 (p1 x p2), ..., An. (p x q)(q x r) ka guna
 * p*q*r cost karta hai. Guna ka KRAM (brackets kahan lagayein) kul cost ko bahut zyada badalta hai,
 * result wahi rehta hai.
 * STATE      m[i][j] = A_i .. A_j ko guna karne ki sabse sasti cost
 * TRANSITION m[i][j] = split k (i <= k < j) par min
 *                      m[i][k] + m[k+1][j] + p[i-1] * p[k] * p[j]
 * ORDER      interval LAMBAI se (chhote intervals pehle) - har ek chhote walon par nirbhar hai
 * O(n^3). Split table se optimal parenthesisation print karo.
 * Interval DP pattern: "range [i, j] ko process karne ka best tareeka, yeh chunkar ki kahan
 * todna hai / aakhir mein kya karna hai". Burst balloons, stick kaatne ki min cost, optimal BST,
 * palindrome partitioning sab aise dikhte hain.
 * Saari bracketings (Catalan jitni) par brute force se jaancha gaya.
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
