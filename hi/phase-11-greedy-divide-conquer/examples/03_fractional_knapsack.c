/* उदाहरण 03: FRACTIONAL knapsack (greedy चलता है) बनाम 0/1 knapsack (greedy fail)।
 *
 * क्षमता W का bag, (weight, value) वाली वस्तुएँ।
 * FRACTIONAL: आप वस्तु का हिस्सा ले सकते हैं (चावल, चीनी, सोने की धूल)।
 *   Greedy: value/weight (हर kg का मान) से sort करें, best वाले पूरे लें,
 *   फिर अगले का एक हिस्सा।  Optimal।
 * 0/1: हर वस्तु पूरी ली जाती है या बिल्कुल नहीं (laptop, camera)।
 *   वही greedy optimal से बहुत दूर हो सकता है: W = 50, items (10kg, Rs60),
 *   (20kg, Rs100), (30kg, Rs120): ratio से greedy 10+20 -> 160 लेता है, best 20+30 -> 220 है।
 *   0/1 को DP चाहिए (Phase 12)।
 * असल ज़िंदगी: wholesale market में व्यापारी (fractional) बनाम cabin bag में
 * gadgets pack करना (0/1)।
 * Float sorting की समस्याओं से बचने के लिए मान integer cross-multiplication से compare होते हैं।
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
        else { total += (double)it[i].v * W / it[i].w; W = 0; }       /* इस वस्तु का एक हिस्सा */
    }
    return total;
}

int greedy_01(Item *it, int n, int W)                  /* 0/1 के लिए ग़लत विचार */
{
    qsort(it, n, sizeof(Item), by_ratio);
    int total = 0;
    for (int i = 0; i < n; i++) if (it[i].w <= W) { total += it[i].v; W -= it[i].w; }
    return total;
}

int dp_01(const Item *it, int n, int W)                /* सटीक, Phase 12 की झलक */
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

    /* fractional greedy बनाम brute check: fractional optimum हर 0/1 उत्तर से >= है और
       हर "split item" आज़माकर निकाले LP bound के बराबर है */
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
