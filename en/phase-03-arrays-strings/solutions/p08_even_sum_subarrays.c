/* Problem 08: Count subarrays whose sum is EVEN.
 *   sum(l..r) = P[r+1] - P[l] is even  <=>  P[r+1] and P[l] have the SAME parity.
 *   So count prefix sums (including P[0] = 0) that are even (E) and odd (O):
 *   answer = C(E,2) + C(O,2) = E(E-1)/2 + O(O-1)/2.   O(n)
 *   Odd-sum subarrays = E * O.
 */
#include <stdio.h>
#include <assert.h>
#include "common_rand.h"

long long count_even(const int *a, int n)
{
    long long even = 1, odd = 0;          /* P[0] = 0 is even */
    int parity = 0;
    for (int i = 0; i < n; i++) {
        parity ^= (a[i] & 1);             /* parity of the running prefix sum */
        if (parity) odd++; else even++;
    }
    return even * (even - 1) / 2 + odd * (odd - 1) / 2;
}

int main(void)
{
    int a[] = {1, 2, 3, 4};              /* first test case: a small fixed array */
    int r[300];
    for (int t = 0; t < 300; t++) {
        int n = t == 0 ? 4 : rnd_range(1, 300);
        if (t == 0) for (int i = 0; i < 4; i++) r[i] = a[i];
        else for (int i = 0; i < n; i++) r[i] = rnd_range(-100, 100);
        long long b = 0;
        for (int l = 0; l < n; l++) { long long s = 0; for (int k = l; k < n; k++) { s += r[k]; b += (s % 2 == 0); } }
        assert(count_even(r, n) == b);
        if (t == 0) printf("[1,2,3,4] has %lld even-sum subarrays\n", b);
    }
    printf("p08 OK\n");
    return 0;
}
