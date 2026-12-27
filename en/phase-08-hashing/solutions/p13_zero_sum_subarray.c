/* Problem 13: Does a subarray with sum 0 exist? If yes, return one (l, r).
 *   [4, 2, -3, 1, 6] -> yes, [2, -3, 1]
 * Two equal prefix sums P[l] == P[r+1]  <=>  a[l..r] sums to 0.
 * Real life: a running balance that returns to an old value means everything in
 * between cancelled out.
 */
#include <stdio.h>
#include <assert.h>
#include "hmap.h"
#include "rnd.h"

int zero_sum(const int *a, int n, int *l, int *r)
{
    HMap *m = hm_new(n + 1);
    hm_put(m, 0, 0);                                    /* prefix index 0 = before a[0] */
    long long P = 0;
    int found = 0;
    for (int i = 0; i < n && !found; i++) {
        P += a[i];
        long long j;
        if (hm_get(m, P, &j)) { *l = (int)j; *r = i; found = 1; }
        else hm_put(m, P, i + 1);                       /* prefix index i+1 */
    }
    hm_free(m);
    return found;
}

int main(void)
{
    int a[] = {4, 2, -3, 1, 6}, l, r;
    assert(zero_sum(a, 5, &l, &r) && l == 1 && r == 3);
    int b[] = {1, 2, 3};
    assert(!zero_sum(b, 3, &l, &r));
    int c[400];
    for (int t = 0; t < 2000; t++) {
        int n = rnd(0, 60);
        for (int i = 0; i < n; i++) c[i] = rnd(-20, 20);
        int want = 0;
        for (int x = 0; x < n && !want; x++) { long long s = 0; for (int y = x; y < n; y++) { s += c[y]; if (!s) { want = 1; break; } } }
        int got = zero_sum(c, n, &l, &r);
        assert(got == want);
        if (got) { long long s = 0; for (int i = l; i <= r; i++) s += c[i]; assert(s == 0 && l <= r); }
    }
    printf("p13 OK\n");
    return 0;
}
