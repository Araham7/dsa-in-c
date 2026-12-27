/* Example 15: FIXED-BLOCK MEMORY POOL - allocator jo firmware sach mein use karta hai.
 *
 * Microcontroller par malloc: non-deterministic time, ghanton chalne ke baad FRAGMENTATION,
 * kabhi-kabhi bilkul allowed nahi (MISRA, safety standards).
 * Pool: ek static array barabar blocks mein bata; free blocks ek linked
 * list banate hain jo KHUD BLOCKS KE ANDAR SE PIROYI hai (free block apne pehle bytes mein
 * agle free block ka pointer rakhta hai). alloc = head pop karo, free = wapas push karo.
 * Dono O(1), koi fragmentation nahi, koi chhipe headers nahi, deterministic timing.
 * Asli zindagi: RTOS message buffers (FreeRTOS, Zephyr mem_slab), network packet buffers,
 * game engines (bullets, particles), koi bhi "ek size ke kai chhote objects".
 * Hum check karte hain: koi block do baar nahi diya, free kiye blocks wapas aate hain, double-free aur
 * foreign-pointer frees PAKDE jaate hain (debug checks), aur random alloc/free stress.
 */
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <assert.h>
#include "../solutions/rnd.h"

#define BLOCK_SIZE 32                                  /* har block mein bytes (>= sizeof(void *)) */
#define NBLOCKS 64

typedef struct {
    _Alignas(max_align_t) unsigned char mem[NBLOCKS * BLOCK_SIZE];   /* static storage */
    void *free_list;
    int used;
    unsigned char in_use[NBLOCKS];                     /* sirf debug: double free pakadta hai */
} Pool;

void pool_init(Pool *p)
{
    p->free_list = NULL; p->used = 0;
    memset(p->in_use, 0, sizeof p->in_use);
    for (int i = NBLOCKS - 1; i >= 0; i--) {           /* har block ko free list par piro do */
        void *blk = p->mem + i * BLOCK_SIZE;
        *(void **)blk = p->free_list;
        p->free_list = blk;
    }
}

void *pool_alloc(Pool *p)
{
    if (!p->free_list) return NULL;                    /* pool khatam: caller ko sambhaalna hoga */
    void *blk = p->free_list;
    p->free_list = *(void **)blk;                      /* pop */
    p->in_use[((unsigned char *)blk - p->mem) / BLOCK_SIZE] = 1;
    p->used++;
    return blk;
}

int pool_free(Pool *p, void *blk)                      /* galat free par 0 return karta hai */
{
    uintptr_t off = (uintptr_t)((unsigned char *)blk - p->mem);
    if ((unsigned char *)blk < p->mem || off >= sizeof p->mem || off % BLOCK_SIZE) return 0;   /* hamara nahi */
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
    assert(pool_alloc(&p) == NULL);                    /* khatam */
    for (int i = 0; i < NBLOCKS; i++) for (int j = 0; j < BLOCK_SIZE; j++) assert(((unsigned char *)all[i])[j] == i);   /* koi overlap nahi */
    assert(pool_free(&p, all[5]) && !pool_free(&p, all[5]));   /* double free pakda gaya */
    int x;
    assert(!pool_free(&p, &x) && !pool_free(&p, (unsigned char *)all[7] + 1));   /* foreign / misaligned */
    assert(pool_alloc(&p) == all[5]);                  /* LIFO: abhi free hua block pehle wapas aata hai */
    for (int i = 0; i < NBLOCKS; i++) pool_free(&p, all[i]);
    assert(p.used == 0);

    void *held[NBLOCKS]; int nh = 0;                   /* ek saade model ke khilaaf random stress */
    for (int it = 0; it < 200000; it++) {
        if ((rnd(0, 1) || !nh) && nh < NBLOCKS) {
            void *b = pool_alloc(&p);
            assert(b);
            for (int i = 0; i < nh; i++) assert(held[i] != b);   /* kabhi do baar nahi diya */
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
