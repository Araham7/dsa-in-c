/* प्रश्न 27: लंबाई L की stick को दिए positions पर काटने की न्यूनतम cost; हर cut
 *             काटे जा रहे टुकड़े की CURRENT लंबाई जितना cost करता है। क्रम चुनें।
 *   L = 7, cuts {1, 3, 4, 5} -> 16
 * Cuts sort करें और ends जोड़ें: p = [0, c1, ..., ck, L]।
 *   dp[i][j] = p[i] और p[j] के बीच सख़्ती से सभी cuts करने की min cost
 *            = (p[j] - p[i]) + i < k < j पर dp[i][k] + dp[k][j] का min
 *   (टुकड़े के अंदर पहला cut उसकी पूरी लंबाई जितना cost करता है)
 * Interval DP, O(k^3)। सभी cut orders पर brute force से जाँचा गया।
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

static int cmpi(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }

long long min_cut_cost(int L, int *cuts, int k)
{
    int p[40], m = k + 2;
    long long dp[40][40] = {{0}};
    qsort(cuts, k, sizeof(int), cmpi);
    p[0] = 0; p[m - 1] = L;
    for (int i = 0; i < k; i++) p[i + 1] = cuts[i];
    for (int len = 2; len < m; len++)
        for (int i = 0; i + len < m; i++) {
            int j = i + len;
            dp[i][j] = -1;
            for (int t = i + 1; t < j; t++) { long long c = dp[i][t] + dp[t][j]; if (dp[i][j] < 0 || c < dp[i][j]) dp[i][j] = c; }
            dp[i][j] += p[j] - p[i];
        }
    return dp[0][m - 1];
}

static long long brute(int lo, int hi, const int *cuts, int k)   /* टुकड़ा [lo, hi], अंदर के हर cut को काटें */
{
    long long best = -1;
    for (int i = 0; i < k; i++) if (cuts[i] > lo && cuts[i] < hi) {
        long long c = (hi - lo) + brute(lo, cuts[i], cuts, k) + brute(cuts[i], hi, cuts, k);
        if (best < 0 || c < best) best = c;
    }
    return best < 0 ? 0 : best;
}

int main(void)
{
    int a[] = {1, 3, 4, 5};
    assert(min_cut_cost(7, a, 4) == 16);
    int c[10];
    for (int it = 0; it < 2000; it++) {
        int L = rnd(2, 40), k = 0;
        char used[41] = {0};
        for (int t = rnd(0, 7); t > 0; t--) { int x = rnd(1, L - 1); if (!used[x]) { used[x] = 1; c[k++] = x; } }
        long long want = brute(0, L, c, k);
        assert(min_cut_cost(L, c, k) == want);
    }
    printf("p27 OK\n");
    return 0;
}
