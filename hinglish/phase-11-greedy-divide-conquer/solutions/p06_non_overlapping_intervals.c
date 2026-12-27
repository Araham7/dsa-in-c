/* Problem 06: Kam se kam kitne intervals HATAYEIN taaki baaki overlap na karein.
 *             Yahan intervals half-open [s, e) hain: [1,2] aur [2,3] overlap NAHI karte.
 *   [[1,2],[2,3],[3,4],[1,3]] -> 1
 * = n - (maximum non-overlapping set) = n - activity selection (END se sort).
 * Subsets par brute force se jaancha gaya.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

typedef struct { int s, e; } Iv;
static int by_end(const void *a, const void *b) { return ((const Iv *)a)->e - ((const Iv *)b)->e; }

int erase_overlaps(Iv *a, int n)
{
    qsort(a, n, sizeof(Iv), by_end);
    int kept = 0, end = -1000000;
    for (int i = 0; i < n; i++) if (a[i].s >= end) { kept++; end = a[i].e; }
    return n - kept;
}

int main(void)
{
    Iv a[] = {{1, 2}, {2, 3}, {3, 4}, {1, 3}}, b[] = {{1, 2}, {1, 2}, {1, 2}};
    assert(erase_overlaps(a, 4) == 1 && erase_overlaps(b, 3) == 2);
    Iv x[14];
    for (int it = 0; it < 3000; it++) {
        int n = rnd(0, 12);
        for (int i = 0; i < n; i++) { x[i].s = rnd(-10, 10); x[i].e = x[i].s + rnd(1, 6); }
        int keep = 0;
        for (int mask = 0; mask < (1 << n); mask++) {
            int ok = 1;
            for (int i = 0; i < n && ok; i++) for (int j = i + 1; j < n; j++) if ((mask >> i & 1) && (mask >> j & 1) && x[i].s < x[j].e && x[j].s < x[i].e) { ok = 0; break; }
            if (ok && __builtin_popcount(mask) > keep) keep = __builtin_popcount(mask);
        }
        assert(erase_overlaps(x, n) == n - keep);
    }
    printf("p06 OK\n");
    return 0;
}
