/* সমস্যা 13: IPO / "capital maximise করো"। তোমার কাছে capital W আর সর্বোচ্চ k-টি
 *             project একের পর এক শেষ করতে পারো। Project i শুরু করতে capital[i] লাগে আর
 *             শেষ হলে profit[i] যোগ করে (capital খরচ হয় না)। চূড়ান্ত capital?
 * Greedy: সবসময় সেই সবচেয়ে লাভজনক project করো যা এখন সাধ্যের মধ্যে।
 *   - project-গুলো প্রয়োজনীয় capital অনুযায়ী sort করো
 *   - প্রতিটি নতুন সাধ্য project-এর profit একটি MAX-heap-এ রাখো
 *   - সেরাটি বের করো, যোগ করো, k বার পুনরাবৃত্তি করো
 * আগে ছোট profit নেওয়া কখনো সাহায্য করে না: capital শুধু বাড়ে, তাই যা
 * এখন সাধ্যের মধ্যে তা পরেও সাধ্যের মধ্যে থাকবে।
 * সব ordered পছন্দে brute force দিয়ে যাচাই (ছোট k, n)।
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
    Heap h = {0};                                      /* negation দিয়ে max-heap */
    int i = 0;
    for (int done = 0; done < k; done++) {
        while (i < n && p[i].cap <= W) heap_push(&h, -(long long)p[i++].profit);
        if (!h.n) break;                               /* কিছুই সাধ্যের মধ্যে নেই */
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
