/* heap.h - long long keys ka ek badhne wala binary MIN-heap, heap problems mein use hota hai.
 *   Heap h = {0};  heap_push(&h, x);  heap_top(&h);  heap_pop(&h);  h.n;  heap_free(&h);
 * Max-heap: -x push karo aur jo pop ho use negate karo.
 * Extra data chahiye? Use key mein pack karo (jaise value * 2^20 + index).
 */
#ifndef HEAP_H
#define HEAP_H
#include <stdlib.h>

typedef struct { long long *a; int n, cap; } Heap;

static inline void heap_push(Heap *h, long long x)
{
    if (h->n == h->cap) { h->cap = h->cap ? 2 * h->cap : 16; h->a = realloc(h->a, h->cap * sizeof(long long)); }
    int i = h->n++;
    while (i > 0 && h->a[(i - 1) / 2] > x) { h->a[i] = h->a[(i - 1) / 2]; i = (i - 1) / 2; }   /* parents ko neeche le jao, phir x daal do */
    h->a[i] = x;
}
static inline long long heap_top(const Heap *h) { return h->a[0]; }
static inline long long heap_pop(Heap *h)
{
    long long top = h->a[0], x = h->a[--h->n];
    int i = 0;
    for (;;) {
        int c = 2 * i + 1;
        if (c >= h->n) break;
        if (c + 1 < h->n && h->a[c + 1] < h->a[c]) c++;
        if (h->a[c] >= x) break;
        h->a[i] = h->a[c];
        i = c;
    }
    if (h->n) h->a[i] = x;
    return top;
}
static inline void heap_free(Heap *h) { free(h->a); h->a = NULL; h->n = h->cap = 0; }
#endif
