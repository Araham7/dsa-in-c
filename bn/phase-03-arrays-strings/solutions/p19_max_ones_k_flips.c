/* সমস্যা 19: বাইনারি অ্যারে; সর্বোচ্চ k-টি শূন্যকে 1 করা যায়। 1-এর দীর্ঘতম রান?
 *   [1,1,1,0,0,0,1,1,1,1,0], k = 2 -> 6
 * একই: সর্বোচ্চ k শূন্যওয়ালা দীর্ঘতম window। পরিবর্তনশীল sliding window।
 */
#include <stdio.h>
#include <assert.h>
#include "common_rand.h"

int longest_ones(const int *a, int n, int k)
{
    int l = 0, zeros = 0, best = 0;
    for (int r = 0; r < n; r++) {
        zeros += (a[r] == 0);
        while (zeros > k) zeros -= (a[l++] == 0);
        if (r - l + 1 > best) best = r - l + 1;
    }
    return best;
}

int main(void)
{
    int a[] = {1, 1, 1, 0, 0, 0, 1, 1, 1, 1, 0};
    assert(longest_ones(a, 11, 2) == 6);
    int r[200];
    for (int t = 0; t < 400; t++) {
        int n = rnd_range(1, 200), k = rnd_range(0, 5), best = 0;
        for (int i = 0; i < n; i++) r[i] = rnd_range(0, 1);
        for (int l = 0; l < n; l++) { int z = 0; for (int q = l; q < n; q++) { z += !r[q]; if (z > k) break; if (q - l + 1 > best) best = q - l + 1; } }
        assert(longest_ones(r, n, k) == best);
    }
    printf("p19 OK\n");
    return 0;
}
