/*
 * 16_stack_using_queue.c
 * ----------------------
 * Topic : EK QUEUE se bana STACK.
 *   push x: x enqueue karo, phir purane items ko uske peeche ghumao
 *           (dequeue + enqueue size-1 baar) taaki x FRONT par ho.
 *   pop   : dequeue
 * push O(n) hai, pop O(1). Dikhata hai ki dono structures ek doosre ki nakal kar sakte hain.
 */

#include <stdio.h>
#include <assert.h>

#define CAP 1024
static int q[CAP], qf, qn;                      /* circular queue: front index, count */
static void enq(int x) { q[(qf + qn) % CAP] = x; qn++; }
static int deq(void)   { int x = q[qf]; qf = (qf + 1) % CAP; qn--; return x; }

void push(int x)
{
    enq(x);
    for (int i = 0; i < qn - 1; i++) enq(deq());   /* purane items ko x ke peeche le jao */
}
int pop(int *x) { if (!qn) return 0; *x = deq(); return 1; }

int main(void)
{
    for (int i = 1; i <= 5; i++) push(i * 10);
    int x;
    printf("pop order: ");
    while (pop(&x)) printf("%d ", x);
    printf("(LIFO)\n");
    push(1); push(2); assert(pop(&x) && x == 2); push(3); assert(pop(&x) && x == 3); assert(pop(&x) && x == 1);
    return 0;
}
