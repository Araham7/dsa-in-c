/* Problem 22: STREAM mein k-th largest element: add(x) ab tak jode gaye sab ka
 *             maujooda k-th largest return karta hai.
 *   k = 3, start [4,5,8,2]: add 3 -> 4, add 5 -> 5, add 10 -> 5, add 9 -> 8, add 4 -> 8
 * Dekhe gaye k sabse badon ka MIN-heap rakho. Uska root k-th largest hai.
 * add(x): push; agar size > k, sabse chhota pop karo.   Har add O(log k).
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "heap.h"
#include "rnd.h"

typedef struct { Heap h; int k; } KthLargest;

int kl_add(KthLargest *s, int x)
{
    heap_push(&s->h, x);
    if (s->h.n > s->k) heap_pop(&s->h);
    return (int)heap_top(&s->h);
}

static int cmp_desc(const void *a, const void *b) { int x = *(const int *)a, y = *(const int *)b; return (y > x) - (y < x); }

int main(void)
{
    KthLargest s = {{0}, 3};
    int init[] = {4, 5, 8, 2}, adds[] = {3, 5, 10, 9, 4}, want[] = {4, 5, 5, 8, 8};
    for (int i = 0; i < 4; i++) kl_add(&s, init[i]);
    for (int i = 0; i < 5; i++) assert(kl_add(&s, adds[i]) == want[i]);
    heap_free(&s.h);
    int all[3000], tmp[3000];
    for (int it = 0; it < 50; it++) {
        KthLargest r = {{0}, rnd(1, 20)};
        for (int i = 0; i < 1500; i++) {
            all[i] = rnd(-1000, 1000);
            int got = kl_add(&r, all[i]);
            if (i + 1 >= r.k && i % 37 == 0) {
                for (int j = 0; j <= i; j++) tmp[j] = all[j];
                qsort(tmp, i + 1, sizeof(int), cmp_desc);
                assert(got == tmp[r.k - 1]);
            }
        }
        heap_free(&r.h);
    }
    printf("p22 OK\n");
    return 0;
}
