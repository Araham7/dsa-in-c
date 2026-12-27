/* प्रश्न 17: वे subsequences (स्थान से उपसमुच्चय) गिनें जिनका योग k है।
 *             तत्व ऋणात्मक या शून्य हो सकते हैं, इसलिए योग पर कोई pruning नहीं।
 *   [1,2,1], k = 2 -> 2  ({1,1} और {2})
 * Pick / not-pick, प्रिंट करने की बजाय गिनती लौटाता है। O(2^n)।
 * सभी 2^n उपसमुच्चयों पर bitmask लूप से मिलान किया।
 */
#include <stdio.h>
#include <assert.h>
#include "common_rand.h"

long long count_k(const int *a, int n, int i, long long k)
{
    if (i == n) return k == 0;
    return count_k(a, n, i + 1, k - a[i]) + count_k(a, n, i + 1, k);
}

int main(void)
{
    int a[] = {1, 2, 1};
    assert(count_k(a, 3, 0, 2) == 2);
    int r[16];
    for (int t = 0; t < 200; t++) {
        int n = rnd_range(0, 16), k = rnd_range(-5, 10);
        for (int i = 0; i < n; i++) r[i] = rnd_range(-3, 5);
        long long b = 0;
        for (int m = 0; m < (1 << n); m++) {
            int s = 0;
            for (int i = 0; i < n; i++) if (m >> i & 1) s += r[i];
            b += (s == k);
        }
        assert(count_k(r, n, 0, k) == b);
    }
    printf("p17 OK\n");
    return 0;
}
