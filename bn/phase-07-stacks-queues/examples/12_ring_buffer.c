/*
 * 12_ring_buffer.c
 * ----------------
 * বিষয় : Embedded-systems-এর ring buffer (যেমন UART receive buffer)।
 *
 * একটি interrupt (PRODUCER) আসা bytes 'head'-এ লেখে; main loop
 * (CONSUMER) সেগুলো 'tail'-এ পড়ে। চিরাচরিত কৌশল:
 *   - size একটি POWER OF TWO, তাই "% SIZE" হয়ে যায় "& (SIZE - 1)" (দ্রুত, ভাগ নেই)
 *   - head আর tail free-running unsigned counter; কখনো reset হয় না।
 *     count = head - tail তাদের overflow-এর পরেও চলে (unsigned wrap-around)।
 *   - full  : head - tail == SIZE      empty: head == tail
 *   - ঠিক একটি producer আর একটি consumer থাকলে, প্রতিটি দিক শুধু নিজের index
 *     লেখে, তাই এই structure ISR <-> main যোগাযোগে জনপ্রিয়
 *     (আসল MCU-তে index 'volatile' হতে হবে / সঠিক barrier ব্যবহার করতে হবে)।
 */

#include <stdio.h>
#include <stdint.h>
#include <assert.h>

#define RB_SIZE 8u                          /* power of two হতে হবে */
#define RB_MASK (RB_SIZE - 1u)

typedef struct {
    uint8_t buf[RB_SIZE];
    uint32_t head;                          /* এ পর্যন্ত লেখা মোট bytes */
    uint32_t tail;                          /* এ পর্যন্ত পড়া মোট bytes    */
} Ring;

static uint32_t rb_count(const Ring *r) { return r->head - r->tail; }     /* wrap-safe */

int rb_put(Ring *r, uint8_t b)              /* producer পক্ষ (যেমন UART ISR) */
{
    if (rb_count(r) == RB_SIZE) return 0;   /* full: byte বাদ পড়ল (একটি "overrun") */
    r->buf[r->head & RB_MASK] = b;
    r->head++;
    return 1;
}

int rb_get(Ring *r, uint8_t *b)             /* consumer পক্ষ (main loop) */
{
    if (r->head == r->tail) return 0;       /* ফাঁকা */
    *b = r->buf[r->tail & RB_MASK];
    r->tail++;
    return 1;
}

int main(void)
{
    Ring r = {.head = 0xFFFFFFF8u, .tail = 0xFFFFFFF8u};   /* ইচ্ছে করে overflow-এর কাছে শুরু */
    const char *msg = "HELLO DSA IN C!";
    uint8_t got[64];
    int k = 0, sent = 0, dropped = 0;
    for (const char *p = msg; *p; p++) {    /* producer দ্রুত: 3-এর burst, consumer 2 পড়ে */
        if (rb_put(&r, (uint8_t)*p)) sent++; else dropped++;
        if ((p - msg) % 3 == 2) { uint8_t b; for (int i = 0; i < 2 && rb_get(&r, &b); i++) got[k++] = b; }
    }
    uint8_t b;
    while (rb_get(&r, &b)) got[k++] = b;
    got[k] = '\0';
    printf("received \"%s\" (%d bytes, %d dropped), counters wrapped past 2^32: head=%u\n",
           (char *)got, k, dropped, (unsigned)r.head);
    assert(k == sent && dropped == 0);
    assert(r.head < 0xFFFFFFF8u);           /* সত্যিই 2^32 পেরিয়ে ঘুরে এসেছে */
    return 0;
}
