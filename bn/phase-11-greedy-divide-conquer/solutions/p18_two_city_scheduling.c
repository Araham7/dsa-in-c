/* সমস্যা 18: Two-city scheduling। 2n জন; ব্যক্তি i-কে city A-তে পাঠানোর খরচ a[i],
 *             city B-তে b[i]। প্রতিটি city-তে ঠিক n জন যায়। ন্যূনতম মোট খরচ?
 * Greedy: ধরো সবাই B-তে যায় (b-এর যোগফল), তারপর n জনকে A-তে "switch" করতে হবে;
 * ব্যক্তি i-কে switch করলে খরচ a[i] - b[i] বদলায়। n-টি ক্ষুদ্রতম
 * পার্থক্য বাছো: (a - b) অনুযায়ী sort করো, প্রথম n A-তে, বাকি B-তে।
 * 2n থেকে n বাছার সব উপায়ে brute force দিয়ে যাচাই।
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
