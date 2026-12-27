/*
 * 15_queue_two_stacks.c
 * ---------------------
 * Topic : A QUEUE built from TWO STACKS (a classic interview question).
 *
 *   in_stack : receives every enqueue
 *   out_stack: serves dequeues. When it is empty, pour ALL of in_stack into it -
 *              this reverses the order, so the oldest item ends up on top.
 *
 *   enqueue 1 2 3:  in=[1 2 3]  out=[]
 *   dequeue      :  pour -> in=[] out=[3 2 1] -> pop 1
 *   dequeue      :  pop 2 (no pouring needed)
 * Each item is moved at most once from in to out -> AMORTISED O(1) per operation,
 * even though a single dequeue can cost O(n). We count the moves to prove it.
 */

#include <stdio.h>
#include <assert.h>

#define CAP 100000
static int in_s[CAP], in_top, out_s[CAP], out_top;
static long long moves;

void enqueue(int x) { in_s[in_top++] = x; }

int dequeue(int *x)
{
    if (out_top == 0)
        while (in_top) { out_s[out_top++] = in_s[--in_top]; moves++; }   /* pour */
    if (out_top == 0) return 0;
    *x = out_s[--out_top];
    return 1;
}

int main(void)
{
    int x, expect = 0, total = 0;
    unsigned r = 3;
    for (int t = 0; t < 200000; t++) {
        r = r * 1664525u + 1013904223u;
        if ((r >> 30) != 0 && total < CAP - 1) { enqueue(total++); }
        else if (dequeue(&x)) { assert(x == expect++); }
    }
    while (dequeue(&x)) assert(x == expect++);
    assert(expect == total);
    printf("%d items, %lld moves between stacks (<= one move per item: amortised O(1))\n", total, moves);
    assert(moves <= total);
    return 0;
}
