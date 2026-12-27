/* Problem 28: Do stacks se queue, aur element moves GINO taaki amortised cost
 *             dikhe: har element 'in' se 'out' mein zyada se zyada ek baar jaata hai,
 *             isliye kul moves <= pushes ki sankhya  =>  O(1) amortised.
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

#define CAP 100000
typedef struct { int in[CAP], nin, out[CAP], nout; long moves; } Q2S;

void q_push(Q2S *q, int x) { q->in[q->nin++] = x; }
static void shift(Q2S *q) { if (!q->nout) while (q->nin) { q->out[q->nout++] = q->in[--q->nin]; q->moves++; } }
int q_pop(Q2S *q) { shift(q); return q->out[--q->nout]; }
int q_peek(Q2S *q) { shift(q); return q->out[q->nout - 1]; }
int q_empty(const Q2S *q) { return !q->nin && !q->nout; }

int main(void)
{
    static Q2S q;
    static int ref[CAP];
    int head = 0, tail = 0;
    long pushes = 0;
    for (int s = 0; s < 90000; s++) {
        if (rnd(0, 2) || head == tail) { int v = rnd(0, 1 << 20); q_push(&q, v); ref[tail++] = v; pushes++; }
        else { assert(q_peek(&q) == ref[head]); assert(q_pop(&q) == ref[head++]); }
    }
    while (head < tail) assert(q_pop(&q) == ref[head++]);
    assert(q_empty(&q));
    assert(q.moves <= pushes);                         /* amortised tark, jaancha gaya */
    printf("pushes=%ld moves=%ld\n", pushes, q.moves);
    printf("p28 OK\n");
    return 0;
}
