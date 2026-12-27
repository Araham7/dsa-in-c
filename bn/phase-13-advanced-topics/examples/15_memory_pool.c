/* উদাহরণ 15: FIXED-BLOCK MEMORY POOL - firmware আসলে যে allocator ব্যবহার করে।
 *
 * Microcontroller-এ malloc: অনির্ধারিত সময়, ঘণ্টার পর ঘণ্টা চলার পর FRAGMENTATION,
 * কখনো একেবারেই অনুমোদিত নয় (MISRA, safety standard)।
 * Pool: একটি static অ্যারে সমান block-এ ভাগ; free block একটি linked
 * list বানায় যা BLOCK-এর ভেতর দিয়েই গাঁথা (free block তার প্রথম byte-এ
 * পরের free block-এর pointer রাখে)। alloc = head pop করো, free = আবার push করো।
 * দুটোই O(1), fragmentation নেই, লুকানো header নেই, নির্ধারিত timing।
 * বাস্তব জীবন: RTOS message buffer (FreeRTOS, Zephyr mem_slab), network packet buffer,
 * game engine (bullet, particle), যেকোনো "একই আকারের অনেক ছোট object"।
 * যাচাই করি: কোনো block দুবার দেওয়া হয় না, free করা block ফিরে আসে, double-free আর
 * বাইরের-pointer free ধরা পড়ে (debug যাচাই), আর random alloc/free stress।
 */
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <assert.h>
#include "../solutions/rnd.h"

#define BLOCK_SIZE 32                                  /* প্রতি block-এ byte (>= sizeof(void *)) */
#define NBLOCKS 64

typedef struct {
    _Alignas(max_align_t) unsigned char mem[NBLOCKS * BLOCK_SIZE];   /* static storage */
    void *free_list;
    int used;
    unsigned char in_use[NBLOCKS];                     /* শুধু debug: double free ধরে */
} Pool;

void pool_init(Pool *p)
{
    p->free_list = NULL; p->used = 0;
    memset(p->in_use, 0, sizeof p->in_use);
    for (int i = NBLOCKS - 1; i >= 0; i--) {           /* প্রতিটি block free list-এ গাঁথো */
        void *blk = p->mem + i * BLOCK_SIZE;
        *(void **)blk = p->free_list;
        p->free_list = blk;
    }
}

void *pool_alloc(Pool *p)
{
    if (!p->free_list) return NULL;                    /* pool শেষ: caller-কে সামলাতে হবে */
    void *blk = p->free_list;
    p->free_list = *(void **)blk;                      /* pop */
    p->in_use[((unsigned char *)blk - p->mem) / BLOCK_SIZE] = 1;
    p->used++;
    return blk;
}

int pool_free(Pool *p, void *blk)                      /* ভুল free-তে 0 ফেরত দেয় */
{
    uintptr_t off = (uintptr_t)((unsigned char *)blk - p->mem);
    if ((unsigned char *)blk < p->mem || off >= sizeof p->mem || off % BLOCK_SIZE) return 0;   /* আমাদের নয় */
    int idx = (int)(off / BLOCK_SIZE);
    if (!p->in_use[idx]) return 0;                     /* double free */
    p->in_use[idx] = 0;
    *(void **)blk = p->free_list;                      /* push */
    p->free_list = blk;
    p->used--;
    return 1;
}

int main(void)
{
    static Pool p;
    pool_init(&p);
    void *all[NBLOCKS];
    for (int i = 0; i < NBLOCKS; i++) { all[i] = pool_alloc(&p); assert(all[i]); memset(all[i], i, BLOCK_SIZE); }
    assert(pool_alloc(&p) == NULL);                    /* শেষ */
    for (int i = 0; i < NBLOCKS; i++) for (int j = 0; j < BLOCK_SIZE; j++) assert(((unsigned char *)all[i])[j] == i);   /* overlap নেই */
    assert(pool_free(&p, all[5]) && !pool_free(&p, all[5]));   /* double free ধরা পড়েছে */
    int x;
    assert(!pool_free(&p, &x) && !pool_free(&p, (unsigned char *)all[7] + 1));   /* বাইরের / misaligned */
    assert(pool_alloc(&p) == all[5]);                  /* LIFO: সদ্য free হওয়া block আগে ফিরে আসে */
    for (int i = 0; i < NBLOCKS; i++) pool_free(&p, all[i]);
    assert(p.used == 0);

    void *held[NBLOCKS]; int nh = 0;                   /* একটি সাধারণ model-এর বিপরীতে random stress */
    for (int it = 0; it < 200000; it++) {
        if ((rnd(0, 1) || !nh) && nh < NBLOCKS) {
            void *b = pool_alloc(&p);
            assert(b);
            for (int i = 0; i < nh; i++) assert(held[i] != b);   /* কখনো দুবার দেওয়া হয়নি */
            held[nh++] = b;
        } else {
            int i = rnd(0, nh - 1);
            assert(pool_free(&p, held[i]));
            held[i] = held[--nh];
        }
        assert(p.used == nh);
    }
    printf("memory pool OK (%d blocks of %d bytes, O(1) alloc/free)\n", NBLOCKS, BLOCK_SIZE);
    return 0;
}
