/* Problem 38: Count subarrays with EXACTLY k distinct values.
 *   [1,2,1,2,3], k=2 -> 7;   [1,2,1,3,4], k=3 -> 3
 * "Exactly k" is hard to slide directly, but "AT MOST k" is easy:
 *   atMost(k): for each right end r, shrink left until the window has <= k
 *              distinct values; all (r - left + 1) subarrays ending at r count.
 *   exactly(k) = atMost(k) - atMost(k - 1).
 * Map value -> count in the window. O(n).
 */
#include <stdio.h>
#include <assert.h>
#include "hmap.h"
#include "rnd.h"

static long long at_most(const int *a, int n, int k)
{
    if (k < 0) return 0;
    HMap *m = hm_new(n);
    long long ans = 0;
    int left = 0, distinct = 0;
    for (int r = 0; r < n; r++) {
        if ((*hm_ref(m, a[r], 0))++ == 0) distinct++;
        while (distinct > k) {
            long long *c = hm_ref(m, a[left], 0);
            if (--*c == 0) { distinct--; hm_del(m, a[left]); }
            left++;
        }
        ans += r - left + 1;
    }
    hm_free(m);
    return ans;
}

long long exactly_k(const int *a, int n, int k) { return at_most(a, n, k) - at_most(a, n, k - 1); }

int main(void)
{
    int a[] = {1, 2, 1, 2, 3}, b[] = {1, 2, 1, 3, 4};
    assert(exactly_k(a, 5, 2) == 7 && exactly_k(b, 5, 3) == 3);
    int c[400];
    for (int t = 0; t < 300; t++) {
        int n = rnd(0, 400), k = rnd(1, 6);
        for (int i = 0; i < n; i++) c[i] = rnd(0, 7);
        long long want = 0;
        for (int l = 0; l < n; l++) {
            int seen[8] = {0}, d = 0;
            for (int r = l; r < n; r++) { if (!seen[c[r]]++) d++; want += d == k; }
        }
        assert(exactly_k(c, n, k) == want);
    }
    printf("p38 OK\n");
    return 0;
}
