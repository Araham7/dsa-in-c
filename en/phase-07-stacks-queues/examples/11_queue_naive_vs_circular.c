/*
 * 11_queue_naive_vs_circular.c
 * ----------------------------
 * Topic : QUEUE = First In, First Out (FIFO). enqueue at the REAR, dequeue at
 *         the FRONT.
 *
 * Naive array queue: front and rear only move RIGHT. After many operations the
 * queue "drifts" to the end of the array and reports FULL even though the front
 * slots are empty:
 *     [ _ _ _ _ 7 8 ]   front = 4, rear = 6 = CAP  -> "full" with 4 free slots!
 *
 * CIRCULAR queue (ring buffer): indices wrap around with % CAP.
 *     enqueue: data[(front + count) % CAP] = x; count++
 *     dequeue: x = data[front]; front = (front + 1) % CAP; count--
 * Keeping 'count' makes full (count == CAP) and empty (count == 0) easy to tell apart.
 */

#include <stdio.h>
#include <assert.h>

#define CAP 6

/* ---- naive version (to show the problem) ---- */
typedef struct { int data[CAP], front, rear; } NaiveQ;
int nq_enqueue(NaiveQ *q, int x) { if (q->rear == CAP) return 0; q->data[q->rear++] = x; return 1; }
int nq_dequeue(NaiveQ *q, int *x) { if (q->front == q->rear) return 0; *x = q->data[q->front++]; return 1; }

/* ---- circular version ---- */
typedef struct { int data[CAP], front, count; } CircQ;
int cq_enqueue(CircQ *q, int x)
{
    if (q->count == CAP) return 0;                       /* full */
    q->data[(q->front + q->count) % CAP] = x;            /* rear wraps around */
    q->count++;
    return 1;
}
int cq_dequeue(CircQ *q, int *x)
{
    if (q->count == 0) return 0;                         /* empty */
    *x = q->data[q->front];
    q->front = (q->front + 1) % CAP;                     /* front wraps around */
    q->count--;
    return 1;
}

int main(void)
{
    NaiveQ n = {.front = 0, .rear = 0};
    CircQ c = {.front = 0, .count = 0};
    int x, naive_ok = 1, circ_ok = 1;
    for (int round = 0; round < 10; round++) {           /* enqueue 2, dequeue 2, repeatedly */
        for (int k = 0; k < 2; k++) { naive_ok &= nq_enqueue(&n, round); circ_ok &= cq_enqueue(&c, round); }
        for (int k = 0; k < 2; k++) { nq_dequeue(&n, &x); cq_dequeue(&c, &x); }
    }
    printf("naive queue after 10 rounds: %s (only 0 items inside!)\n", naive_ok ? "fine" : "reported FULL");
    printf("circular queue after 10 rounds: %s\n", circ_ok ? "fine" : "full");
    assert(!naive_ok && circ_ok);

    for (int i = 0; i < CAP; i++) assert(cq_enqueue(&c, i));
    assert(!cq_enqueue(&c, 99));                         /* really full now */
    for (int i = 0; i < CAP; i++) { assert(cq_dequeue(&c, &x) && x == i); }   /* FIFO order */
    assert(!cq_dequeue(&c, &x));
    return 0;
}
