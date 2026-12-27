/* प्रश्न 30: ASSIGNMENT problem: n workers, n jobs, cost[w][j]। हर worker को
 *             ठीक एक job दें (सब अलग) न्यूनतम कुल cost के साथ। n <= 15।
 * Bitmask DP: workers को क्रम 0, 1, 2, ... में assign करें; mask record करता है कौन से JOBS
 * ले लिए गए। Set bits की संख्या बताती है अगला worker कौन है।
 *   dp[mask | 1<<j] = min(dp[mask] + cost[popcount(mask)][j])    j के लिए जो mask में नहीं
 * O(2^n * n) - n = 15 के लिए यह ~500k steps है बनाम 15! = 1.3 trillion permutations।
 * (Hungarian एल्गोरिदम इसे O(n^3) में करता है - इस course के बाहर।)
 * Permutations (n <= 8) पर brute force से जाँचा गया।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

#define MAXN 15
long long assign(int n, int c[][MAXN])
{
    long long *dp = malloc((1 << n) * sizeof(long long));
    for (int m = 0; m < (1 << n); m++) dp[m] = 1LL << 60;
    dp[0] = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        if (dp[mask] == 1LL << 60) continue;
        int w = __builtin_popcount(mask);              /* अगला worker */
        if (w == n) continue;
        for (int j = 0; j < n; j++) if (!(mask >> j & 1) && dp[mask] + c[w][j] < dp[mask | 1 << j]) dp[mask | 1 << j] = dp[mask] + c[w][j];
    }
    long long r = dp[(1 << n) - 1];
    free(dp);
    return r;
}

static long long best;
static void perm(int *p, int k, int n, int c[][MAXN]) { if (k == n) { long long s = 0; for (int i = 0; i < n; i++) s += c[i][p[i]]; if (s < best) best = s; return; } for (int i = k; i < n; i++) { int t = p[k]; p[k] = p[i]; p[i] = t; perm(p, k + 1, n, c); t = p[k]; p[k] = p[i]; p[i] = t; } }

int main(void)
{
    int c[MAXN][MAXN], p[MAXN];
    for (int it = 0; it < 500; it++) {
        int n = rnd(1, 8);
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) c[i][j] = rnd(1, 100);
        for (int i = 0; i < n; i++) p[i] = i;
        best = 1LL << 60;
        perm(p, 0, n, c);
        assert(assign(n, c) == best);
    }
    for (int i = 0; i < 15; i++) for (int j = 0; j < 15; j++) c[i][j] = rnd(1, 1000);
    printf("15 workers x 15 jobs: min cost %lld\n", assign(15, c));
    printf("p30 OK\n");
    return 0;
}
