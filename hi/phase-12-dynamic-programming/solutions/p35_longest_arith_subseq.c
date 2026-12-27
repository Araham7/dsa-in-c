/* प्रश्न 35: Longest ARITHMETIC subsequence (बराबर अंतर, contiguous नहीं)।
 *   [9, 4, 7, 2, 10] -> 3 (4, 7, 10);   [20, 1, 15, 3, 10, 5, 8] -> 4 (20, 15, 10, 5)
 * dp[i][d] = common difference d के साथ i पर ख़त्म होने वाले सबसे लंबे arithmetic
 *            subsequence की लंबाई।  dp[i][d] = j < i के लिए dp[j][d] + 1, d = a[i] - a[j]
 * यहाँ मान छोटे हैं (0..500), इसलिए [-500, 500] में d एक ऐरे में आ जाता है (offset 500)।
 * O(n^2)। Subsets पर brute force से जाँचा गया।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

#define OFF 500
static short dp[1000][2 * OFF + 1];

int longest_arith(const int *a, int n)
{
    if (n <= 2) return n;
    int best = 2;
    for (int i = 0; i < n; i++) {
        memset(dp[i], 0, sizeof dp[i]);
        for (int j = 0; j < i; j++) {
            int d = a[i] - a[j] + OFF;
            int len = (dp[j][d] ? dp[j][d] : 1) + 1;   /* j का sequence बढ़ाएँ (या एक जोड़ी शुरू करें) */
            if (len > dp[i][d]) dp[i][d] = (short)len;
            if (len > best) best = len;
        }
    }
    return best;
}

int main(void)
{
    int a[] = {9, 4, 7, 2, 10}, b[] = {20, 1, 15, 3, 10, 5, 8};
    assert(longest_arith(a, 5) == 3 && longest_arith(b, 7) == 4);
    int x[16];
    for (int it = 0; it < 3000; it++) {
        int n = rnd(1, 14);
        for (int i = 0; i < n; i++) x[i] = rnd(0, 12);
        int best = 0;
        for (int mask = 1; mask < (1 << n); mask++) {
            int idx[16], k = 0, ok = 1;
            for (int i = 0; i < n; i++) if (mask >> i & 1) idx[k++] = i;
            for (int i = 2; i < k && ok; i++) if (x[idx[i]] - x[idx[i - 1]] != x[idx[1]] - x[idx[0]]) ok = 0;
            if (ok && k > best) best = k;
        }
        assert(longest_arith(x, n) == best);
    }
    printf("p35 OK\n");
    return 0;
}
