/*
 * 13_queue_linked.c
 * -----------------
 * Topic : Queue on a linked list with FRONT and REAR pointers.
 *   enqueue = append at rear (O(1)),  dequeue = remove at front (O(1))
 *
 *   front --> [1] --> [2] --> [3] --> NULL
 *                              ^ rear
 * When the last node is removed, rear must become NULL too.
 */

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

typedef struct qn { int v; struct qn *next; } QNode;
typedef struct { QNode *front, *rear; int size; } Queue;

int enqueue(Queue *q, int v)
{
    QNode *n = malloc(sizeof *n);
    if (!n) return 0;
    n->v = v; n->next = NULL;
    if (q->rear) q->rear->next = n; else q->front = n;
    q->rear = n;
    q->size++;
    return 1;
}

int dequeue(Queue *q, int *out)
{
    if (!q->front) return 0;
    QNode *n = q->front;
    *out = n->v;
    q->front = n->next;
    if (!q->front) q->rear = NULL;            /* queue became empty */
    free(n);
    q->size--;
    return 1;
}

int main(void)
{
    Queue q = {NULL, NULL, 0};
    int x, expect = 0;
    for (int round = 0; round < 1000; round++) {
        for (int k = 0; k < 3; k++) enqueue(&q, round * 3 + k);
        for (int k = 0; k < 2; k++) { assert(dequeue(&q, &x) && x == expect++); }
    }
    while (dequeue(&q, &x)) assert(x == expect++);
    assert(q.front == NULL && q.rear == NULL && q.size == 0);
    printf("3000 items went through in FIFO order\n");
    return 0;
}
