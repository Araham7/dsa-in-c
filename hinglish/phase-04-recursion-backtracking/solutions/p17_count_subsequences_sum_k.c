/* Problem 17: Woh subsequences (position se subsets) gino jinka jod k hai.
 *             Elements negative ya zero ho sakte hain, isliye jod par koi pruning nahi.
 *   [1,2,1], k = 2 -> 2  ({1,1} aur {2})
 * Pick / not-pick, print karne ki jagah counts return karta hai. O(2^n).
 * Saare 2^n subsets par bitmask loop se cross-check kiya.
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
