/* Problem 23: Lagaatar subarray ka maximum product.
 *   [2,3,-2,4] -> 6,  [-2,0,-1] -> 0,  [-2,3,-4] -> 24
 * Kadane variant: negative number sabse chhote product ko sabse bada bana deta hai,
 * isliye i par khatam max aur min DONO product track karo.
 *   agar a[i] < 0, pehle swap(max, min)
 *   max = max(a[i], max * a[i]),  min = min(a[i], min * a[i])
 */
#include <stdio.h>
#include <assert.h>
#include "common_rand.h"

long long max_product(const int *a, int n)
{
    long long mx = a[0], mn = a[0], best = a[0];
    for (int i = 1; i < n; i++) {
        if (a[i] < 0) { long long t = mx; mx = mn; mn = t; }
        mx = (a[i] > mx * a[i]) ? a[i] : mx * a[i];
        mn = (a[i] < mn * a[i]) ? a[i] : mn * a[i];
        if (mx > best) best = mx;
    }
    return best;
}

int main(void)
{
    int a[] = {2, 3, -2, 4}, b[] = {-2, 0, -1}, c[] = {-2, 3, -4};
    assert(max_product(a, 4) == 6 && max_product(b, 3) == 0 && max_product(c, 3) == 24);
    int r[15];
    for (int t = 0; t < 3000; t++) {
        int n = rnd_range(1, 15);
        for (int i = 0; i < n; i++) r[i] = rnd_range(-4, 4);
        long long best = r[0];
        for (int l = 0; l < n; l++) { long long p = 1; for (int k = l; k < n; k++) { p *= r[k]; if (p > best) best = p; } }
        assert(max_product(r, n) == best);
    }
    printf("p23 OK\n");
    return 0;
}
