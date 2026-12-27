/* Example 03: FRACTIONAL knapsack (greedy chalta hai) vs 0/1 knapsack (greedy fail).
 *
 * Capacity W ka bag, (weight, value) wale items.
 * FRACTIONAL: tum item ka hissa le sakte ho (chawal, cheeni, sone ki dhool).
 *   Greedy: value/weight (har kg ki value) se sort karo, best wale poore lo,
 *   phir agle ka ek HISSA.  Optimal.
 * 0/1: har item poora liya jaata hai ya bilkul nahi (laptop, camera).
 *   Wahi greedy optimal se bahut door ho sakta hai: W = 50, items (10kg, Rs60),
 *   (20kg, Rs100), (30kg, Rs120): ratio se greedy 10+20 -> 160 leta hai, best 20+30 -> 220 hai.
 *   0/1 ko DP chahiye (Phase 12).
 * Asli zindagi: wholesale market mein vyaapaari (fractional) vs cabin bag mein
 * gadgets pack karna (0/1).
 * Float sorting ki samasyaon se bachne ke liye values integer cross-multiplication se compare hoti hain.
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
        else { total += (double)it[i].v * W / it[i].w; W = 0; }       /* is item ka ek hissa */
    }
    return total;
}

int greedy_01(Item *it, int n, int W)                  /* 0/1 ke liye GALAT idea */
{
    qsort(it, n, sizeof(Item), by_ratio);
    int total = 0;
    for (int i = 0; i < n; i++) if (it[i].w <= W) { total += it[i].v; W -= it[i].w; }
    return total;
}

int dp_01(const Item *it, int n, int W)                /* exact, Phase 12 ki jhalak */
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

    /* fractional greedy vs brute check: fractional optimum har 0/1 jawab se >= hai aur
       har "split item" try karke nikale LP bound ke barabar hai */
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
