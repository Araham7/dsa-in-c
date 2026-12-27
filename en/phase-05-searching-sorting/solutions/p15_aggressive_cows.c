/* Problem 15: Aggressive cows. Stall positions are given; place k cows so that
 *             the MINIMUM distance between any two cows is as LARGE as possible.
 *   stalls [1,2,4,8,9], k = 3 -> 3   (cows at 1, 4, 8 or 1, 4, 9)
 * "Maximise the minimum": test(g) = can we place k cows with every gap >= g?
 *   greedy: sort stalls, put a cow at the first, then at each stall >= last + g.
 * test is monotone (true ... true false ... false): find the LAST true.
 */
#include <stdio.h>
#include <assert.h>
#include "sort_check.h"

static int can_place(const int *s, int n, int k, int gap)
{
    int placed = 1, last = s[0];
    for (int i = 1; i < n && placed < k; i++)
        if (s[i] - last >= gap) { placed++; last = s[i]; }
    return placed >= k;
}

int max_min_gap(int *s, int n, int k)
{
    qsort(s, n, sizeof *s, sc_cmp);
    int lo = 0, hi = s[n - 1] - s[0];
    while (lo < hi) {
        int mid = lo + (hi - lo + 1) / 2;          /* round UP: we move lo = mid */
        if (can_place(s, n, k, mid)) lo = mid; else hi = mid - 1;
    }
    return lo;
}

/* brute force: try every subset of size k */
static int brute(const int *s, int n, int k)
{
    int best = -1;
    for (int m = 0; m < (1 << n); m++) {
        if (__builtin_popcount(m) != k) continue;
        int prev = -1, g = 1 << 30;
        for (int i = 0; i < n; i++) if (m >> i & 1) { if (prev >= 0 && s[i] - prev < g) g = s[i] - prev; prev = s[i]; }
        if (g > best) best = g;
    }
    return best;
}

int main(void)
{
    int a[] = {1, 2, 8, 4, 9};
    assert(max_min_gap(a, 5, 3) == 3);
    int r[14];
    for (int t = 0; t < 300; t++) {
        int n = sc_rand(2, 14), k = sc_rand(2, n);
        for (int i = 0; i < n; i++) r[i] = sc_rand(0, 100);
        int ans = max_min_gap(r, n, k);       /* sorts r */
        assert(ans == brute(r, n, k));
    }
    printf("p15 OK\n");
    return 0;
}
