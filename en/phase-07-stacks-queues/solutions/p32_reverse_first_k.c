/* Problem 32: Reverse the first k elements of a queue, leaving the rest in order.
 *   [1,2,3,4,5], k=3 -> [3,2,1,4,5]
 * Only queue + stack operations:
 *   1. dequeue k items onto a stack     2. pop them back into the queue (now reversed, at the back)
 *   3. rotate the remaining n-k items from the front to the back.
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

#define CAP 1024
typedef struct { int a[CAP]; unsigned h, t; } Q;
static void enq(Q *q, int x) { q->a[q->t++ & (CAP - 1)] = x; }
static int deq(Q *q) { return q->a[q->h++ & (CAP - 1)]; }
static int qsize(const Q *q) { return (int)(q->t - q->h); }

void reverse_first_k(Q *q, int k)
{
    int st[CAP], top = 0, n = qsize(q);
    for (int i = 0; i < k; i++) st[top++] = deq(q);
    while (top) enq(q, st[--top]);
    for (int i = 0; i < n - k; i++) enq(q, deq(q));
}

int main(void)
{
    for (int t = 0; t < 300; t++) {
        Q q = {.h = 0, .t = 0};
        int n = rnd(0, 200), k = rnd(0, n), a[200];
        for (int i = 0; i < n; i++) { a[i] = rnd(0, 99); enq(&q, a[i]); }
        reverse_first_k(&q, k);
        for (int i = 0; i < n; i++) assert(deq(&q) == (i < k ? a[k - 1 - i] : a[i]));
    }
    printf("p32 OK\n");
    return 0;
}
