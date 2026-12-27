/* Problem 10: Array mein y - x == k (k >= 0) wali DISTINCT value jodiyon (x, y) ki sankhya.
 *   [3,1,4,1,5], k=2 -> 2  ((1,3), (3,5));   [1,3,1,5,4], k=0 -> 1  ((1,1))
 * Har value gino. k > 0 ke liye: aisi values x gino jinke liye x + k maujood ho.
 *                   k = 0 ke liye: kam se kam do baar aane wali values gino.
 */
#include <stdio.h>
#include <assert.h>
#include "hmap.h"
#include "rnd.h"

int pairs_diff(const int *a, int n, int k)
{
    HMap *m = hm_new(n);
    for (int i = 0; i < n; i++) (*hm_ref(m, a[i], 0))++;
    int ans = 0;
    for (int i = 0; i < m->cap; i++) {
        if (m->st[i] != HM_FULL) continue;
        if (k == 0) ans += m->val[i] >= 2;
        else ans += hm_has(m, m->key[i] + k);
    }
    hm_free(m);
    return ans;
}

int main(void)
{
    int a[] = {3, 1, 4, 1, 5}, b[] = {1, 3, 1, 5, 4}, c[] = {1, 2, 3, 4, 5};
    assert(pairs_diff(a, 5, 2) == 2 && pairs_diff(b, 5, 0) == 1 && pairs_diff(c, 5, 1) == 4);
    int d[400];
    for (int t = 0; t < 300; t++) {
        int n = rnd(0, 400), k = rnd(0, 6);
        for (int i = 0; i < n; i++) d[i] = rnd(-20, 20);
        int want = 0;                                    /* brute: range ki saari VALUES x par */
        for (int x = -20; x <= 20; x++) {
            int cx = 0, cy = 0;
            for (int i = 0; i < n; i++) { cx += d[i] == x; cy += d[i] == x + k; }
            if (k == 0 ? cx >= 2 : (cx && cy)) want++;
        }
        assert(pairs_diff(d, n, k) == want);
    }
    printf("p10 OK\n");
    return 0;
}
