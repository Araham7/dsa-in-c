/* Problem 18: Two-city scheduling. 2n people; sending person i to city A costs a[i],
 *             to city B costs b[i]. Exactly n go to each city. Minimum total cost?
 * Greedy: imagine everyone goes to B (sum of b), then n people must "switch" to A;
 * switching person i changes the cost by a[i] - b[i]. Pick the n SMALLEST
 * differences: sort by (a - b), first n to A, rest to B.
 * Checked against brute force over all ways to choose n of 2n.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

typedef struct { int a, b; } Cost;
static int by_diff(const void *x, const void *y) { const Cost *p = x, *q = y; return (p->a - p->b) - (q->a - q->b); }

long long two_city(Cost *c, int n2)
{
    qsort(c, n2, sizeof(Cost), by_diff);
    long long s = 0;
    for (int i = 0; i < n2; i++) s += i < n2 / 2 ? c[i].a : c[i].b;
    return s;
}

int main(void)
{
    Cost x[] = {{10, 20}, {30, 200}, {400, 50}, {30, 20}};
    assert(two_city(x, 4) == 110);
    Cost c[14], d[14];
    for (int it = 0; it < 2000; it++) {
        int n2 = 2 * rnd(1, 7);
        for (int i = 0; i < n2; i++) { c[i].a = rnd(1, 100); c[i].b = rnd(1, 100); d[i] = c[i]; }
        long long best = -1;
        for (int mask = 0; mask < (1 << n2); mask++) {
            if (__builtin_popcount(mask) != n2 / 2) continue;
            long long s = 0;
            for (int i = 0; i < n2; i++) s += (mask >> i & 1) ? d[i].a : d[i].b;
            if (best < 0 || s < best) best = s;
        }
        assert(two_city(c, n2) == best);
    }
    printf("p18 OK\n");
    return 0;
}
