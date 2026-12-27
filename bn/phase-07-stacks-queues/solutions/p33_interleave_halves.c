/* সমস্যা 33: Queue-এর প্রথম অর্ধেক দ্বিতীয় অর্ধেকের সাথে পালা করে মেলাও
 *             (জোড় দৈর্ঘ্য)।  [1,2,3,4,5,6] -> [1,4,2,5,3,6]
 * প্রথম অর্ধেক দ্বিতীয় queue-তে নাও, তারপর পালা করে প্রত্যেকটি থেকে একটি নাও।
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

#define CAP 1024
typedef struct { int a[CAP]; unsigned h, t; } Q;
static void enq(Q *q, int x) { q->a[q->t++ & (CAP - 1)] = x; }
static int deq(Q *q) { return q->a[q->h++ & (CAP - 1)]; }
static int qsize(const Q *q) { return (int)(q->t - q->h); }

void interleave(Q *q)
{
    Q first = {.h = 0, .t = 0};
    int half = qsize(q) / 2;
    for (int i = 0; i < half; i++) enq(&first, deq(q));
    for (int i = 0; i < half; i++) { enq(q, deq(&first)); enq(q, deq(q)); }   /* একটি প্রথম অর্ধেক থেকে, একটি দ্বিতীয় থেকে */
}

int main(void)
{
    Q q = {.h = 0, .t = 0};
    for (int i = 1; i <= 6; i++) enq(&q, i);
    interleave(&q);
    int e[] = {1, 4, 2, 5, 3, 6};
    for (int i = 0; i < 6; i++) assert(deq(&q) == e[i]);
    for (int t = 0; t < 200; t++) {
        Q r = {.h = 0, .t = 0};
        int n = 2 * rnd(0, 100), a[200];
        for (int i = 0; i < n; i++) { a[i] = rnd(0, 999); enq(&r, a[i]); }
        interleave(&r);
        for (int i = 0; i < n / 2; i++) { assert(deq(&r) == a[i]); assert(deq(&r) == a[n / 2 + i]); }
    }
    printf("p33 OK\n");
    return 0;
}
