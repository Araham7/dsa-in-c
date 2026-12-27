/* Problem 26: Capacity k ki circular queue design karo (LeetCode-style API):
 *   enqueue, dequeue, front, rear, is_empty, is_full.
 * head + count use karta hai ("barbaad slot" ki zaroorat nahi). rear index = (head + count - 1) % k.
 * Ek saral shifting-array reference se jaancha gaya.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

typedef struct { int *a; int k, head, count; } CQ;

CQ *cq_new(int k) { CQ *q = malloc(sizeof *q); q->a = malloc(k * sizeof(int)); q->k = k; q->head = q->count = 0; return q; }
void cq_free(CQ *q) { free(q->a); free(q); }
int cq_empty(const CQ *q) { return q->count == 0; }
int cq_full(const CQ *q) { return q->count == q->k; }
int cq_enqueue(CQ *q, int x) { if (cq_full(q)) return 0; q->a[(q->head + q->count) % q->k] = x; q->count++; return 1; }
int cq_dequeue(CQ *q) { if (cq_empty(q)) return 0; q->head = (q->head + 1) % q->k; q->count--; return 1; }
int cq_front(const CQ *q) { return cq_empty(q) ? -1 : q->a[q->head]; }
int cq_rear(const CQ *q) { return cq_empty(q) ? -1 : q->a[(q->head + q->count - 1) % q->k]; }

int main(void)
{
    CQ *q = cq_new(3);
    assert(cq_enqueue(q, 1) && cq_enqueue(q, 2) && cq_enqueue(q, 3) && !cq_enqueue(q, 4));
    assert(cq_rear(q) == 3 && cq_full(q) && cq_dequeue(q) && cq_enqueue(q, 4) && cq_rear(q) == 4 && cq_front(q) == 2);
    cq_free(q);
    for (int t = 0; t < 50; t++) {
        int k = rnd(1, 20), ref[20], n = 0;
        q = cq_new(k);
        for (int s = 0; s < 2000; s++) {
            if (rnd(0, 1)) { int v = rnd(0, 999), ok = cq_enqueue(q, v); assert(ok == (n < k)); if (ok) ref[n++] = v; }
            else { int ok = cq_dequeue(q); assert(ok == (n > 0)); if (ok) { for (int i = 1; i < n; i++) ref[i - 1] = ref[i]; n--; } }
            assert(cq_front(q) == (n ? ref[0] : -1) && cq_rear(q) == (n ? ref[n - 1] : -1));
        }
        cq_free(q);
    }
    printf("p26 OK\n");
    return 0;
}
