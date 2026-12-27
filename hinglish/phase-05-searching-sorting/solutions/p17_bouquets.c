/* Problem 17: m bouquets banane ke kam se kam din. Phool i din bloom[i] par
 *             khilta hai; bouquet ko k PAAS-PAAS khile phool chahiye. Asambhav ho to -1.
 *   bloom [1,10,3,10,2], m = 3, k = 1 -> 3
 * test(day): scan karo, khile phoolon ke runs gino; bouquets += run / k.
 * [min bloom, max bloom] mein din par binary search.
 */
#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

static int bouquets(const int *b, int n, int k, int day)
{
    int made = 0, run = 0;
    for (int i = 0; i < n; i++) {
        if (b[i] <= day) { if (++run == k) { made++; run = 0; } }
        else run = 0;
    }
    return made;
}

int min_days(const int *b, int n, int m, int k)
{
    if ((long long)m * k > n) return -1;
    int lo = b[0], hi = b[0];
    for (int i = 1; i < n; i++) { if (b[i] < lo) lo = b[i]; if (b[i] > hi) hi = b[i]; }
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (bouquets(b, n, k, mid) >= m) hi = mid; else lo = mid + 1;
    }
    return lo;
}

int main(void)
{
    int a[] = {1, 10, 3, 10, 2};
    assert(min_days(a, 5, 3, 1) == 3 && min_days(a, 5, 3, 2) == -1);
    int b[] = {7, 7, 7, 7, 12, 7, 7};
    assert(min_days(b, 7, 2, 3) == 12);
    int r[40];
    for (int t = 0; t < 300; t++) {
        int n = sc_rand(1, 40), m = sc_rand(1, 6), k = sc_rand(1, 5);
        for (int i = 0; i < n; i++) r[i] = sc_rand(1, 30);
        int want = -1;
        for (int d = 1; d <= 30 && want < 0; d++) if (bouquets(r, n, k, d) >= m) want = d;
        assert(min_days(r, n, m, k) == want);
    }
    printf("p17 OK\n");
    return 0;
}
