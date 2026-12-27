/* Problem 12: Theek k sum wale sabse lambe subarray ki LAMBAI (negatives allowed).
 *   [1,-1,5,-2,3], k=3 -> 4   ([1,-1,5,-2]);   [-2,-1,2,1], k=1 -> 2
 * Prefix sum + map  prefix value -> PEHLA index jahan woh aaya.
 * Sirf tab rakho jab prefix naya ho: sabse pehla start sabse lamba subarray deta hai.
 */
#include <stdio.h>
#include <assert.h>
#include "hmap.h"
#include "rnd.h"

int longest_sum_k(const int *a, int n, long long k)
{
    HMap *m = hm_new(n + 1);
    hm_put(m, 0, -1);                                   /* khaali prefix index -1 par "khatam" hota hai */
    long long P = 0;
    int best = 0;
    for (int i = 0; i < n; i++) {
        P += a[i];
        long long j;
        if (hm_get(m, P - k, &j) && i - (int)j > best) best = i - (int)j;
        if (!hm_has(m, P)) hm_put(m, P, i);             /* sirf PEHLA index rakho */
    }
    hm_free(m);
    return best;
}

int main(void)
{
    int a[] = {1, -1, 5, -2, 3}, b[] = {-2, -1, 2, 1};
    assert(longest_sum_k(a, 5, 3) == 4 && longest_sum_k(b, 4, 1) == 2);
    int c[600];
    for (int t = 0; t < 300; t++) {
        int n = rnd(0, 600), k = rnd(-6, 6);
        for (int i = 0; i < n; i++) c[i] = rnd(-4, 4);
        int want = 0;
        for (int l = 0; l < n; l++) { long long s = 0; for (int r = l; r < n; r++) { s += c[r]; if (s == k && r - l + 1 > want) want = r - l + 1; } }
        assert(longest_sum_k(c, n, k) == want);
    }
    printf("p12 OK\n");
    return 0;
}
