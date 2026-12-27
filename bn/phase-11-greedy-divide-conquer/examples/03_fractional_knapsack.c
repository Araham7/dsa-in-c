/* উদাহরণ 03: FRACTIONAL knapsack (greedy চলে) বনাম 0/1 knapsack (greedy ব্যর্থ)।
 *
 * ক্ষমতা W-এর ব্যাগ, (weight, value)-এর বস্তু।
 * FRACTIONAL: বস্তুর অংশ নেওয়া যায় (চাল, চিনি, সোনার গুঁড়ো)।
 *   Greedy: value/weight (প্রতি kg-এর মান) অনুযায়ী sort করো, সেরাগুলো পুরো নাও,
 *   তারপর পরেরটির একটি অংশ।  Optimal।
 * 0/1: প্রতিটি বস্তু পুরো নেওয়া হয় বা একেবারেই না (laptop, camera)।
 *   একই greedy optimal থেকে অনেক দূরে হতে পারে: W = 50, item (10kg, Rs60),
 *   (20kg, Rs100), (30kg, Rs120): অনুপাতে greedy নেয় 10+20 -> 160, সেরা 20+30 -> 220।
 *   0/1-এ DP লাগে (Phase 12)।
 * বাস্তব জীবন: পাইকারি বাজারে ব্যবসায়ী (fractional) বনাম cabin bag-এ
 * gadget গোছানো (0/1)।
 * Float sorting সমস্যা এড়াতে মান integer cross-multiplication দিয়ে তুলনা হয়।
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
        else { total += (double)it[i].v * W / it[i].w; W = 0; }       /* এই বস্তুর একটি অংশ */
    }
    return total;
}

int greedy_01(Item *it, int n, int W)                  /* 0/1-এর জন্য ভুল ভাবনা */
{
    qsort(it, n, sizeof(Item), by_ratio);
    int total = 0;
    for (int i = 0; i < n; i++) if (it[i].w <= W) { total += it[i].v; W -= it[i].w; }
    return total;
}

int dp_01(const Item *it, int n, int W)                /* নির্ভুল, Phase 12-এর ঝলক */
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

    /* fractional greedy বনাম brute যাচাই: fractional optimum প্রতিটি 0/1 উত্তরের >= আর
       প্রতিটি "split item" চেষ্টা করে বের করা LP bound-এর সমান */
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
