/*
 * 12_ring_buffer.c
 * ----------------
 * Topic : Embedded-systems ka ring buffer (jaise UART receive buffer).
 *
 * Ek interrupt (PRODUCER) aane wale bytes 'head' par likhta hai; main loop
 * (CONSUMER) unhe 'tail' par padhta hai. Classic tricks:
 *   - size ek POWER OF TWO hai, isliye "% SIZE" ban jaata hai "& (SIZE - 1)" (tez, koi division nahi)
 *   - head aur tail free-running unsigned counters hain; kabhi reset nahi hote.
 *     count = head - tail unke overflow ke baad bhi chalta hai (unsigned wrap-around).
 *   - full  : head - tail == SIZE      empty: head == tail
 *   - theek ek producer aur ek consumer ke saath, har taraf sirf apna index
 *     likhti hai, isiliye yeh structure ISR <-> main communication ke liye mashhoor hai
 *     (asli MCU par indices 'volatile' bhi hone chahiye / sahi barriers use karne chahiye).
 */

#include <stdio.h>
#include <stdint.h>
#include <assert.h>

#define RB_SIZE 8u                          /* power of two hona chahiye */
#define RB_MASK (RB_SIZE - 1u)

typedef struct {
    uint8_t buf[RB_SIZE];
    uint32_t head;                          /* ab tak likhe kul bytes */
    uint32_t tail;                          /* ab tak padhe kul bytes    */
} Ring;

static uint32_t rb_count(const Ring *r) { return r->head - r->tail; }     /* wrap-safe */

int rb_put(Ring *r, uint8_t b)              /* producer side (jaise UART ISR) */
{
    if (rb_count(r) == RB_SIZE) return 0;   /* full: byte gira (ek "overrun") */
    r->buf[r->head & RB_MASK] = b;
    r->head++;
    return 1;
}

int rb_get(Ring *r, uint8_t *b)             /* consumer side (main loop) */
{
    if (r->head == r->tail) return 0;       /* khaali */
    *b = r->buf[r->tail & RB_MASK];
    r->tail++;
    return 1;
}

int main(void)
{
    Ring r = {.head = 0xFFFFFFF8u, .tail = 0xFFFFFFF8u};   /* jaan-boojhkar overflow ke paas shuru */
    const char *msg = "HELLO DSA IN C!";
    uint8_t got[64];
    int k = 0, sent = 0, dropped = 0;
    for (const char *p = msg; *p; p++) {    /* producer tez hai: 3 ke bursts, consumer 2 padhta hai */
        if (rb_put(&r, (uint8_t)*p)) sent++; else dropped++;
        if ((p - msg) % 3 == 2) { uint8_t b; for (int i = 0; i < 2 && rb_get(&r, &b); i++) got[k++] = b; }
    }
    uint8_t b;
    while (rb_get(&r, &b)) got[k++] = b;
    got[k] = '\0';
    printf("received \"%s\" (%d bytes, %d dropped), counters wrapped past 2^32: head=%u\n",
           (char *)got, k, dropped, (unsigned)r.head);
    assert(k == sent && dropped == 0);
    assert(r.head < 0xFFFFFFF8u);           /* sach mein 2^32 ke paar wrap hua */
    return 0;
}
