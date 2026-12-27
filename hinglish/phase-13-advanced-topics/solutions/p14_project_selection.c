/* Problem 14: PROJECT SELECTION. Har project ka ek profit p[i] hai (negative = ek cost,
 *             jaise machine khareedna). Kuch projects ko doosre CHAHIYE (i needs j: agar tum
 *             i karte ho to j bhi karna hoga). Kul profit maximise karne wala set chuno.
 * Classic min-cut model:
 *   - S -> i capacity p[i] ke saath agar p[i] > 0      (ise kaatna = woh profit chhodna)
 *   - i -> T capacity -p[i] ke saath agar p[i] < 0     (ise kaatna = woh cost chukaana)
 *   - "i needs j" ke liye i -> j capacity INF ke saath   (kabhi kaata nahi ja sakta)
 *   jawab = (positive profits ka sum) - min cut; chuna set = cut ki S side.
 * Requirements ka paalan karne wale saare subsets par brute force se jaancha gaya.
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
        long long chosen = 0;                          /* cut ki S side ek valid, optimal choice honi chahiye */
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
