/* Problem 03: out[i] = product of all elements except a[i], WITHOUT division, O(n).
 *   [1,2,3,4] -> [24,12,8,6]
 * Approach: out[i] = (product of everything LEFT of i) * (product of everything RIGHT of i)
 *   pass 1 (left to right) : out[i] = prefix product
 *   pass 2 (right to left) : multiply by a running suffix product
 * O(n) time, O(1) extra space besides the output. Works with zeros too.
 */
#include <stdio.h>
#include <assert.h>
#include "common_rand.h"

void product_except_self(const int *a, int n, long long *out)
{
    long long left = 1;
    for (int i = 0; i < n; i++) { out[i] = left; left *= a[i]; }
    long long right = 1;
    for (int i = n - 1; i >= 0; i--) { out[i] *= right; right *= a[i]; }
}

int main(void)
{
    int a[] = {1, 2, 3, 4};
    long long o[100];
    product_except_self(a, 4, o);
    assert(o[0] == 24 && o[1] == 12 && o[2] == 8 && o[3] == 6);
    int z[] = {-1, 1, 0, -3, 3};
    product_except_self(z, 5, o);
    assert(o[0] == 0 && o[2] == 9 && o[4] == 0);

    int r[12];
    for (int t = 0; t < 500; t++) {
        int n = rnd_range(1, 12);
        for (int i = 0; i < n; i++) r[i] = rnd_range(-5, 5);
        product_except_self(r, n, o);
        for (int i = 0; i < n; i++) {
            long long p = 1;
            for (int j = 0; j < n; j++) if (j != i) p *= r[j];
            assert(o[i] == p);
        }
    }
    printf("p03 OK\n");
    return 0;
}
