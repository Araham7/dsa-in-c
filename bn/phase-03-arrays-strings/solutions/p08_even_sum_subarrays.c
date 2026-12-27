/* সমস্যা 08: যেসব subarray-এর যোগফল জোড় তা গোনো।
 *   sum(l..r) = P[r+1] - P[l] জোড়  <=>  P[r+1] আর P[l]-এর সমতা একই।
 *   তাই জোড় (E) আর বিজোড় (O) prefix sum গোনো (P[0] = 0 সহ):
 *   উত্তর = C(E,2) + C(O,2) = E(E-1)/2 + O(O-1)/2।   O(n)
 *   বিজোড়-যোগফল subarray = E * O।
 */
#include <stdio.h>
#include <assert.h>
#include "common_rand.h"

long long count_even(const int *a, int n)
{
    long long even = 1, odd = 0;          /* P[0] = 0 জোড় */
    int parity = 0;
    for (int i = 0; i < n; i++) {
        parity ^= (a[i] & 1);             /* চলতি prefix sum-এর সমতা */
        if (parity) odd++; else even++;
    }
    return even * (even - 1) / 2 + odd * (odd - 1) / 2;
}

int main(void)
{
    int a[] = {1, 2, 3, 4};              /* প্রথম পরীক্ষা: একটি ছোট নির্দিষ্ট অ্যারে */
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
