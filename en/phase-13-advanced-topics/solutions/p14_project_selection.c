/* Problem 14: PROJECT SELECTION. Each project has a profit p[i] (negative = a cost,
 *             e.g. buying a machine). Some projects REQUIRE others (i needs j: if you
 *             do i you must also do j). Choose a set to maximise total profit.
 * Classic min-cut model:
 *   - S -> i with capacity p[i] if p[i] > 0      (cutting it = giving up that profit)
 *   - i -> T with capacity -p[i] if p[i] < 0     (cutting it = paying that cost)
 *   - i -> j with capacity INF for "i needs j"   (can never be cut)
 *   answer = (sum of positive profits) - min cut; chosen set = S side of the cut.
 * Checked against brute force over all subsets that respect the requirements.
 */
#include <stdio.h>
#include <assert.h>
#include "flow.h"
#include "rnd.h"

#define INF (1LL << 40)

int main(void)
{
    for (int it = 0; it < 3000; it++) {
        int n = rnd(1, 12), p[12], need[12] = {0}, nd = rnd(0, 2 * n);
        for (int i = 0; i < n; i++) p[i] = rnd(-15, 15);
        Flow f;
        flow_init(&f, n + 2, 3 * n + nd);
        int S = n, T = n + 1;
        long long pos = 0;
        for (int i = 0; i < n; i++) {
            if (p[i] > 0) { flow_add(&f, S, i, p[i]); pos += p[i]; }
            if (p[i] < 0) flow_add(&f, i, T, -p[i]);
        }
        for (int e = 0; e < nd; e++) { int i = rnd(0, n - 1), j = rnd(0, n - 1); if (i != j) { need[i] |= 1 << j; flow_add(&f, i, j, INF); } }
        long long best = pos - flow_max(&f, S, T);
        long long chosen = 0;                          /* the cut's S side must be a valid, optimal choice */
        for (int i = 0; i < n; i++) if (f.reach[i]) { chosen += p[i]; for (int j = 0; j < n; j++) if (need[i] >> j & 1) assert(f.reach[j]); }
        assert(chosen == best);
        long long want = 0;
        for (int mask = 0; mask < (1 << n); mask++) {
            int ok = 1;
            long long s = 0;
            for (int i = 0; i < n && ok; i++) if (mask >> i & 1) { if ((need[i] & mask) != need[i]) ok = 0; s += p[i]; }
            if (ok && s > want) want = s;
        }
        assert(best == want);
        flow_free(&f);
    }
    printf("p14 OK\n");
    return 0;
}
