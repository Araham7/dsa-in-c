/* Problem 34: DO Fenwick trees ke saath range ADD aur range SUM (koi segment tree nahi).
 * [l, r] par x add prefix sum P(i) ko aise badalta hai:
 *     P(i) = sum_{j<=i} a[j] = B1(i) * i - B2(i)
 * jahan   add(l, r, x):  B1.add(l, x);  B1.add(r+1, -x);
 *                        B2.add(l, x*(l-1));  B2.add(r+1, -x*r);
 * (B1 "difference array" rakhta hai; B2 l se pehle ka hissa theek karta hai.)
 * Lazy propagation se chhota; brute force se jaancha gaya.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

typedef struct { long long *b1, *b2; int n; } RangeBIT;
static void add1(long long *b, int n, int i, long long x) { for (; i <= n; i += i & -i) b[i] += x; }
static long long sum1(const long long *b, int i) { long long s = 0; for (; i > 0; i -= i & -i) s += b[i]; return s; }

void range_add(RangeBIT *t, int l, int r, long long x)  /* 1-based, inclusive */
{
    add1(t->b1, t->n, l, x);           add1(t->b1, t->n, r + 1, -x);
    add1(t->b2, t->n, l, x * (l - 1)); add1(t->b2, t->n, r + 1, -x * r);
}
static long long prefix(const RangeBIT *t, int i) { return sum1(t->b1, i) * i - sum1(t->b2, i); }
long long range_sum(const RangeBIT *t, int l, int r) { return prefix(t, r) - prefix(t, l - 1); }

int main(void)
{
    for (int it = 0; it < 30; it++) {
        int n = rnd(1, 1000);
        RangeBIT t = {calloc(n + 2, sizeof(long long)), calloc(n + 2, sizeof(long long)), n + 1};
        long long *ref = calloc(n + 1, sizeof(long long));
        for (int q = 0; q < 3000; q++) {
            int l = rnd(1, n), r = rnd(l, n);
            if (rnd(0, 1)) { long long x = rnd(-100, 100); range_add(&t, l, r, x); for (int i = l; i <= r; i++) ref[i] += x; }
            else { long long w = 0; for (int i = l; i <= r; i++) w += ref[i]; assert(range_sum(&t, l, r) == w); }
        }
        free(t.b1); free(t.b2); free(ref);
    }
    printf("p34 OK\n");
    return 0;
}
