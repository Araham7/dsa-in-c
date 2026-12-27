/* Problem 13: IPO / "capital maximise karo". Tumhare paas capital W hai aur zyada se zyada k
 *             projects ek ke baad ek khatam kar sakte ho. Project i ko SHURU karne ke liye capital[i] chahiye aur
 *             khatam hone par profit[i] jodta hai (capital khatam nahi hota). Aakhri capital?
 * Greedy: hamesha woh SABSE MUNAAFE wala project karo jo tum abhi afford kar sakte ho.
 *   - projects ko zaroori capital se sort karo
 *   - har naye afford hone wale project ka profit ek MAX-heap mein daalo
 *   - best nikaalo, jodo, k baar dohraao
 * Pehle chhota profit karna kabhi madad nahi karta: capital sirf badhta hai, isliye jo bhi
 * abhi afford hota hai woh baad mein bhi afford rahega.
 * Saare ordered choices par brute force se jaancha gaya (chhota k, n).
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "heap.h"
#include "rnd.h"

typedef struct { int cap, profit; } Pr;
static int by_cap(const void *a, const void *b) { return ((const Pr *)a)->cap - ((const Pr *)b)->cap; }

long long max_capital(int k, long long W, Pr *p, int n)
{
    qsort(p, n, sizeof(Pr), by_cap);
    Heap h = {0};                                      /* negation se max-heap */
    int i = 0;
    for (int done = 0; done < k; done++) {
        while (i < n && p[i].cap <= W) heap_push(&h, -(long long)p[i++].profit);
        if (!h.n) break;                               /* kuch afford nahi */
        W += -heap_pop(&h);
    }
    heap_free(&h);
    return W;
}

static long long brute(int k, long long W, const Pr *p, int n, int used)
{
    long long best = W;
    if (!k) return W;
    for (int i = 0; i < n; i++) if (!(used >> i & 1) && p[i].cap <= W) {
        long long r = brute(k - 1, W + p[i].profit, p, n, used | 1 << i);
        if (r > best) best = r;
    }
    return best;
}

int main(void)
{
    Pr a[] = {{0, 1}, {1, 2}, {1, 3}};
    assert(max_capital(2, 0, a, 3) == 4);
    Pr x[8], y[8];
    for (int it = 0; it < 3000; it++) {
        int n = rnd(0, 7), k = rnd(0, 4);
        long long W = rnd(0, 5);
        for (int i = 0; i < n; i++) { x[i].cap = rnd(0, 15); x[i].profit = rnd(0, 6); y[i] = x[i]; }
        assert(max_capital(k, W, y, n) == brute(k, W, x, n, 0));
    }
    printf("p13 OK\n");
    return 0;
}
