/*
 * 12_ring_buffer.c
 * ----------------
 * विषय : Embedded-systems का ring buffer (जैसे UART receive buffer)।
 *
 * एक interrupt (PRODUCER) आने वाले bytes 'head' पर लिखता है; main loop
 * (CONSUMER) उन्हें 'tail' पर पढ़ता है। प्रसिद्ध तरकीबें:
 *   - size एक POWER OF TWO है, इसलिए "% SIZE" बन जाता है "& (SIZE - 1)" (तेज़, कोई भाग नहीं)
 *   - head और tail free-running unsigned counters हैं; कभी reset नहीं होते।
 *     count = head - tail उनके overflow के बाद भी चलता है (unsigned wrap-around)।
 *   - full  : head - tail == SIZE      empty: head == tail
 *   - ठीक एक producer और एक consumer के साथ, हर ओर सिर्फ़ अपना index
 *     लिखती है, इसीलिए यह structure ISR <-> main communication के लिए प्रसिद्ध है
 *     (असली MCU पर indices 'volatile' भी होने चाहिए / सही barriers इस्तेमाल करने चाहिए)।
 */

#include <stdio.h>
#include <stdint.h>
#include <assert.h>

#define RB_SIZE 8u                          /* power of two होना चाहिए */
#define RB_MASK (RB_SIZE - 1u)

typedef struct {
    uint8_t buf[RB_SIZE];
    uint32_t head;                          /* अब तक लिखे कुल bytes */
    uint32_t tail;                          /* अब तक पढ़े कुल bytes    */
} Ring;

static uint32_t rb_count(const Ring *r) { return r->head - r->tail; }     /* wrap-safe */

int rb_put(Ring *r, uint8_t b)              /* producer पक्ष (जैसे UART ISR) */
{
    if (rb_count(r) == RB_SIZE) return 0;   /* full: byte गिरा (एक "overrun") */
    r->buf[r->head & RB_MASK] = b;
    r->head++;
    return 1;
}

int rb_get(Ring *r, uint8_t *b)             /* consumer पक्ष (main loop) */
{
    if (r->head == r->tail) return 0;       /* ख़ाली */
    *b = r->buf[r->tail & RB_MASK];
    r->tail++;
    return 1;
}

int main(void)
{
    Ring r = {.head = 0xFFFFFFF8u, .tail = 0xFFFFFFF8u};   /* जान-बूझकर overflow के पास शुरू */
    const char *msg = "HELLO DSA IN C!";
    uint8_t got[64];
    int k = 0, sent = 0, dropped = 0;
    for (const char *p = msg; *p; p++) {    /* producer तेज़ है: 3 के bursts, consumer 2 पढ़ता है */
        if (rb_put(&r, (uint8_t)*p)) sent++; else dropped++;
        if ((p - msg) % 3 == 2) { uint8_t b; for (int i = 0; i < 2 && rb_get(&r, &b); i++) got[k++] = b; }
    }
    uint8_t b;
    while (rb_get(&r, &b)) got[k++] = b;
    got[k] = '\0';
    printf("received \"%s\" (%d bytes, %d dropped), counters wrapped past 2^32: head=%u\n",
           (char *)got, k, dropped, (unsigned)r.head);
    assert(k == sent && dropped == 0);
    assert(r.head < 0xFFFFFFF8u);           /* सच में 2^32 के पार wrap हुआ */
    return 0;
}
