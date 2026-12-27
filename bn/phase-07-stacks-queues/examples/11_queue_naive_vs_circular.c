/*
 * 11_queue_naive_vs_circular.c
 * ----------------------------
 * বিষয় : QUEUE = First In, First Out (FIFO)। REAR-এ enqueue, FRONT থেকে
 *         dequeue।
 *
 * সরল অ্যারে queue: front আর rear শুধু ডানে যায়। অনেক অপারেশনের পর
 * queue অ্যারের শেষে "সরে" যায় আর সামনের ঘর ফাঁকা থাকলেও
 * FULL বলে:
 *     [ _ _ _ _ 7 8 ]   front = 4, rear = 6 = CAP  -> 4টি ফাঁকা ঘর নিয়ে "full"!
 *
 * CIRCULAR queue (ring buffer): index % CAP দিয়ে ঘুরে আসে।
 *     enqueue: data[(front + count) % CAP] = x; count++
 *     dequeue: x = data[front]; front = (front + 1) % CAP; count--
 * 'count' রাখলে full (count == CAP) আর empty (count == 0) আলাদা চেনা সহজ।
 */

#include <stdio.h>
#include <assert.h>

#define CAP 6

/* ---- naive সংস্করণ (সমস্যা দেখাতে) ---- */
typedef struct { int data[CAP], front, rear; } NaiveQ;
int nq_enqueue(NaiveQ *q, int x) { if (q->rear == CAP) return 0; q->data[q->rear++] = x; return 1; }
int nq_dequeue(NaiveQ *q, int *x) { if (q->front == q->rear) return 0; *x = q->data[q->front++]; return 1; }

/* ---- circular সংস্করণ ---- */
typedef struct { int data[CAP], front, count; } CircQ;
int cq_enqueue(CircQ *q, int x)
{
    if (q->count == CAP) return 0;                       /* full */
    q->data[(q->front + q->count) % CAP] = x;            /* rear ঘুরে আসে */
    q->count++;
    return 1;
}
int cq_dequeue(CircQ *q, int *x)
{
    if (q->count == 0) return 0;                         /* ফাঁকা */
    *x = q->data[q->front];
    q->front = (q->front + 1) % CAP;                     /* front ঘুরে আসে */
    q->count--;
    return 1;
}

int main(void)
{
    NaiveQ n = {.front = 0, .rear = 0};
    CircQ c = {.front = 0, .count = 0};
    int x, naive_ok = 1, circ_ok = 1;
    for (int round = 0; round < 10; round++) {           /* বারবার enqueue 2, dequeue 2 */
        for (int k = 0; k < 2; k++) { naive_ok &= nq_enqueue(&n, round); circ_ok &= cq_enqueue(&c, round); }
        for (int k = 0; k < 2; k++) { nq_dequeue(&n, &x); cq_dequeue(&c, &x); }
    }
    printf("naive queue after 10 rounds: %s (only 0 items inside!)\n", naive_ok ? "fine" : "reported FULL");
    printf("circular queue after 10 rounds: %s\n", circ_ok ? "fine" : "full");
    assert(!naive_ok && circ_ok);

    for (int i = 0; i < CAP; i++) assert(cq_enqueue(&c, i));
    assert(!cq_enqueue(&c, 99));                         /* এখন সত্যিই full */
    for (int i = 0; i < CAP; i++) { assert(cq_dequeue(&c, &x) && x == i); }   /* FIFO ক্রম */
    assert(!cq_dequeue(&c, &x));
    return 0;
}
