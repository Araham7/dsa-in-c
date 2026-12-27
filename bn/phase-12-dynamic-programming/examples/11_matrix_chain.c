/* উদাহরণ 11: INTERVAL DP - matrix chain multiplication।
 *
 * Matrix A1 (p0 x p1), A2 (p1 x p2), ..., An। (p x q)(q x r) গুণের খরচ
 * p*q*r। গুণের ক্রম (বন্ধনী কোথায়) মোট খরচ বিপুল বদলায়,
 * ফল একই থাকে।
 * STATE      m[i][j] = A_i .. A_j গুণ করার সবচেয়ে সস্তা খরচ
 * TRANSITION m[i][j] = split k (i <= k < j)-এর ওপর min
 *                      m[i][k] + m[k+1][j] + p[i-1] * p[k] * p[j]
 * ORDER      interval দৈর্ঘ্য অনুযায়ী (ছোট interval আগে) - প্রতিটি ছোটগুলোর ওপর নির্ভর করে
 * O(n^3)। Split table থেকে optimal বন্ধনী print করো।
 * Interval DP pattern: "পরিসর [i, j] process করার সেরা উপায়, কোথায়
 * ভাঙবে / শেষে কী করবে তা বেছে"। Burst balloons, লাঠি কাটার min cost, optimal BST,
 * palindrome partitioning সবই এমন।
 * সব bracketing-এ (Catalan সংখ্যক) brute force দিয়ে যাচাই।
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
