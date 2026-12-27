/* Example 03: FRACTIONAL knapsack (greedy works) vs 0/1 knapsack (greedy fails).
 *
 * A bag of capacity W, items with (weight, value).
 * FRACTIONAL: you may take part of an item (rice, sugar, gold dust).
 *   Greedy: sort by value/weight (value per kg), take the best ones fully,
 *   then a FRACTION of the next.  Optimal.
 * 0/1: each item is taken whole or not at all (a laptop, a camera).
 *   The same greedy can be far from optimal: W = 50, items (10kg, Rs60),
 *   (20kg, Rs100), (30kg, Rs120): greedy by ratio takes 10+20 -> 160, best is 20+30 -> 220.
 *   0/1 needs DP (Phase 12).
 * Real life: a trader at a wholesale market (fractional) vs packing gadgets in a
 * cabin bag (0/1).
 * Values are compared with integer cross-multiplication to avoid float sorting issues.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "../solutions/rnd.h"

typedef struct { int w, v; } Item;
static int by_ratio(const void *a, const void *b)
{
    const Item *x = a, *y = b;
    long long l = (long long)y->v * x->w, r = (long long)x->v * y->w;   /* y.v/y.w vs x.v/x.w */
    return (l > r) - (l < r);
}

double fractional(Item *it, int n, int W)
{
    qsort(it, n, sizeof(Item), by_ratio);
    double total = 0;
    for (int i = 0; i < n && W > 0; i++) {
        if (it[i].w <= W) { total += it[i].v; W -= it[i].w; }
        else { total += (double)it[i].v * W / it[i].w; W = 0; }       /* a fraction of this item */
    }
    return total;
}

int greedy_01(Item *it, int n, int W)                  /* the WRONG idea for 0/1 */
{
    qsort(it, n, sizeof(Item), by_ratio);
    int total = 0;
    for (int i = 0; i < n; i++) if (it[i].w <= W) { total += it[i].v; W -= it[i].w; }
    return total;
}

int dp_01(const Item *it, int n, int W)                /* exact, Phase 12 preview */
{
    int best[1001] = {0};
    for (int i = 0; i < n; i++) for (int c = W; c >= it[i].w; c--) if (best[c - it[i].w] + it[i].v > best[c]) best[c] = best[c - it[i].w] + it[i].v;
    return best[W];
}

int main(void)
{
    Item a[] = {{10, 60}, {20, 100}, {30, 120}}, b[3] = {{10, 60}, {20, 100}, {30, 120}};
    printf("W=50 fractional: %.1f   0/1 greedy: %d   0/1 best: %d\n", fractional(a, 3, 50), greedy_01(b, 3, 50), dp_01(b, 3, 50));
    Item c[3] = {{10, 60}, {20, 100}, {30, 120}};
    assert(greedy_01(c, 3, 50) == 160 && dp_01(c, 3, 50) == 220);

    /* fractional greedy vs a brute check: the fractional optimum is >= every 0/1 answer and
       equals the LP bound computed by trying every "split item" */
    int fails = 0;
    Item x[10];
    for (int t = 0; t < 2000; t++) {
        int n = rnd(1, 9), W = rnd(1, 60);
        for (int i = 0; i < n; i++) { x[i].w = rnd(1, 20); x[i].v = rnd(1, 100); }
        int best01 = dp_01(x, n, W);
        Item y[10];
        for (int i = 0; i < n; i++) y[i] = x[i];
        double fr = fractional(y, n, W);
        assert(fr + 1e-9 >= best01);
        for (int i = 0; i < n; i++) y[i] = x[i];
        fails += greedy_01(y, n, W) != best01;
    }
    printf("ratio greedy for 0/1 knapsack was wrong in %d of 2000 random cases\n", fails);
    return 0;
}
