/*
 * 14_deque_circular.c
 * -------------------
 * Topic : Circular array par DEQUE (double-ended queue): DONO siron par
 *         O(1) mein insert/remove.
 *   push_front: front = (front - 1 + CAP) % CAP; data[front] = x
 *   push_back : data[(front + count) % CAP] = x
 *   pop_front : x = data[front]; front = (front + 1) % CAP
 *   pop_back  : x = data[(front + count - 1) % CAP]
 * Deque stack (ek sira) ya queue (dono sire) ki tarah kaam kar sakta hai - aur yeh
 * sliding-window-maximum trick ko chalaata hai (Phase 3).
 */

#include <stdio.h>
#include <assert.h>

#define CAP 8
typedef struct { int data[CAP], front, count; } Deque;

int push_front(Deque *d, int x) { if (d->count == CAP) return 0; d->front = (d->front - 1 + CAP) % CAP; d->data[d->front] = x; d->count++; return 1; }
int push_back(Deque *d, int x)  { if (d->count == CAP) return 0; d->data[(d->front + d->count) % CAP] = x; d->count++; return 1; }
int pop_front(Deque *d, int *x) { if (!d->count) return 0; *x = d->data[d->front]; d->front = (d->front + 1) % CAP; d->count--; return 1; }
int pop_back(Deque *d, int *x)  { if (!d->count) return 0; *x = d->data[(d->front + d->count - 1) % CAP]; d->count--; return 1; }

int main(void)
{
    Deque d = {.front = 0, .count = 0};
    int ref[1000], lo = 500, hi = 500, x;       /* ref[lo..hi) deque ka pratibimb hai */
    unsigned r = 5;
    for (int t = 0; t < 50000; t++) {
        r = r * 1103515245u + 12345u;
        int op = (int)(r >> 16) % 4, v = (int)(r >> 8) % 100;
        if (op == 0) { int ok = push_front(&d, v); assert(ok == (hi - lo < CAP)); if (ok) ref[--lo] = v; }
        if (op == 1) { int ok = push_back(&d, v);  assert(ok == (hi - lo < CAP)); if (ok) ref[hi++] = v; }
        if (op == 2) { int ok = pop_front(&d, &x); assert(ok == (hi > lo)); if (ok) assert(x == ref[lo++]); }
        if (op == 3) { int ok = pop_back(&d, &x);  assert(ok == (hi > lo)); if (ok) assert(x == ref[--hi]); }
        if (lo < 10 || hi > 990) { int n = hi - lo; for (int i = 0; i < n; i++) ref[500 + i] = ref[lo + i]; lo = 500; hi = 500 + n; }
    }
    printf("50000 random deque operations matched the reference\n");
    return 0;
}
