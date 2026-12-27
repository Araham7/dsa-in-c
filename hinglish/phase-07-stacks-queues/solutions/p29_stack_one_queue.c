/* Problem 29: EK queue se stack. push(x): x enqueue karo, phir pichhle
 *             size elements ko peeche ghumao - x ab front par hai.
 *             push O(n), pop/top O(1).
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

#define CAP 1024                                     /* power of two ring */
typedef struct { int a[CAP]; unsigned head, tail; } Q;
static void enq(Q *q, int x) { q->a[q->tail++ & (CAP - 1)] = x; }
static int deq(Q *q) { return q->a[q->head++ & (CAP - 1)]; }
static int qsize(const Q *q) { return (int)(q->tail - q->head); }

typedef struct { Q q; } Stack;
void st_push(Stack *s, int x)
{
    int n = qsize(&s->q);
    enq(&s->q, x);
    while (n--) enq(&s->q, deq(&s->q));            /* purane elements ko x ke peeche le jao */
}
int st_pop(Stack *s) { return deq(&s->q); }
int st_top(Stack *s) { return s->q.a[s->q.head & (CAP - 1)]; }

int main(void)
{
    static Stack s;
    int ref[1000], n = 0;
    for (int t = 0; t < 20000; t++) {
        if ((rnd(0, 1) && n < 500) || n == 0) { int v = rnd(0, 999); st_push(&s, v); ref[n++] = v; }
        else { assert(st_top(&s) == ref[n - 1]); assert(st_pop(&s) == ref[--n]); }
    }
    printf("p29 OK\n");
    return 0;
}
