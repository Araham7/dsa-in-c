/*
 * 12_ring_buffer.c
 * ----------------
 * Topic : The embedded-systems ring buffer (e.g. UART receive buffer).
 *
 * An interrupt (PRODUCER) writes incoming bytes at 'head'; the main loop
 * (CONSUMER) reads them at 'tail'. Classic tricks:
 *   - size is a POWER OF TWO, so "% SIZE" becomes "& (SIZE - 1)" (fast, no division)
 *   - head and tail are free-running unsigned counters; they are never reset.
 *     count = head - tail works even after they overflow (unsigned wrap-around).
 *   - full  : head - tail == SIZE      empty: head == tail
 *   - with exactly one producer and one consumer, each side writes only its own
 *     index, which is why this structure is popular for ISR <-> main communication
 *     (on a real MCU the indices must also be 'volatile' / use proper barriers).
 */

#include <stdio.h>
#include <stdint.h>
#include <assert.h>

#define RB_SIZE 8u                          /* must be a power of two */
#define RB_MASK (RB_SIZE - 1u)

typedef struct {
    uint8_t buf[RB_SIZE];
    uint32_t head;                          /* total bytes ever written */
    uint32_t tail;                          /* total bytes ever read    */
} Ring;

static uint32_t rb_count(const Ring *r) { return r->head - r->tail; }     /* wrap-safe */

int rb_put(Ring *r, uint8_t b)              /* producer side (e.g. UART ISR) */
{
    if (rb_count(r) == RB_SIZE) return 0;   /* full: byte dropped (an "overrun") */
    r->buf[r->head & RB_MASK] = b;
    r->head++;
    return 1;
}

int rb_get(Ring *r, uint8_t *b)             /* consumer side (main loop) */
{
    if (r->head == r->tail) return 0;       /* empty */
    *b = r->buf[r->tail & RB_MASK];
    r->tail++;
    return 1;
}

int main(void)
{
    Ring r = {.head = 0xFFFFFFF8u, .tail = 0xFFFFFFF8u};   /* start near overflow on purpose */
    const char *msg = "HELLO DSA IN C!";
    uint8_t got[64];
    int k = 0, sent = 0, dropped = 0;
    for (const char *p = msg; *p; p++) {    /* producer is faster: bursts of 3, consumer reads 2 */
        if (rb_put(&r, (uint8_t)*p)) sent++; else dropped++;
        if ((p - msg) % 3 == 2) { uint8_t b; for (int i = 0; i < 2 && rb_get(&r, &b); i++) got[k++] = b; }
    }
    uint8_t b;
    while (rb_get(&r, &b)) got[k++] = b;
    got[k] = '\0';
    printf("received \"%s\" (%d bytes, %d dropped), counters wrapped past 2^32: head=%u\n",
           (char *)got, k, dropped, (unsigned)r.head);
    assert(k == sent && dropped == 0);
    assert(r.head < 0xFFFFFFF8u);           /* really wrapped around past 2^32 */
    return 0;
}
