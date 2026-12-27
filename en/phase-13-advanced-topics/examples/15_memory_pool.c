/* Example 15: A FIXED-BLOCK MEMORY POOL - the allocator firmware actually uses.
 *
 * malloc on a microcontroller: non-deterministic time, FRAGMENTATION after hours of
 * running, sometimes not allowed at all (MISRA, safety standards).
 * A pool: one static array split into equal blocks; the free blocks form a linked
 * list THREADED THROUGH THE BLOCKS THEMSELVES (a free block stores the pointer to the
 * next free block in its first bytes). alloc = pop the head, free = push it back.
 * Both O(1), no fragmentation, no hidden headers, deterministic timing.
 * Real life: RTOS message buffers (FreeRTOS, Zephyr mem_slab), network packet buffers,
 * game engines (bullets, particles), any "many small objects of one size".
 * We check: no block handed out twice, freed blocks come back, double-free and
 * foreign-pointer frees are DETECTED (debug checks), and stress random alloc/free.
 */
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <assert.h>
#include "../solutions/rnd.h"

#define BLOCK_SIZE 32                                  /* bytes per block (>= sizeof(void *)) */
#define NBLOCKS 64

typedef struct {
    _Alignas(max_align_t) unsigned char mem[NBLOCKS * BLOCK_SIZE];   /* the static storage */
    void *free_list;
    int used;
    unsigned char in_use[NBLOCKS];                     /* debug only: catches double free */
} Pool;

void pool_init(Pool *p)
{
    p->free_list = NULL; p->used = 0;
    memset(p->in_use, 0, sizeof p->in_use);
    for (int i = NBLOCKS - 1; i >= 0; i--) {           /* thread every block onto the free list */
        void *blk = p->mem + i * BLOCK_SIZE;
        *(void **)blk = p->free_list;
        p->free_list = blk;
    }
}

void *pool_alloc(Pool *p)
{
    if (!p->free_list) return NULL;                    /* pool exhausted: caller must handle it */
    void *blk = p->free_list;
    p->free_list = *(void **)blk;                      /* pop */
    p->in_use[((unsigned char *)blk - p->mem) / BLOCK_SIZE] = 1;
    p->used++;
    return blk;
}

int pool_free(Pool *p, void *blk)                      /* returns 0 on a bad free */
{
    uintptr_t off = (uintptr_t)((unsigned char *)blk - p->mem);
    if ((unsigned char *)blk < p->mem || off >= sizeof p->mem || off % BLOCK_SIZE) return 0;   /* not ours */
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
    assert(pool_alloc(&p) == NULL);                    /* exhausted */
    for (int i = 0; i < NBLOCKS; i++) for (int j = 0; j < BLOCK_SIZE; j++) assert(((unsigned char *)all[i])[j] == i);   /* no overlap */
    assert(pool_free(&p, all[5]) && !pool_free(&p, all[5]));   /* double free detected */
    int x;
    assert(!pool_free(&p, &x) && !pool_free(&p, (unsigned char *)all[7] + 1));   /* foreign / misaligned */
    assert(pool_alloc(&p) == all[5]);                  /* LIFO: the block just freed comes back first */
    for (int i = 0; i < NBLOCKS; i++) pool_free(&p, all[i]);
    assert(p.used == 0);

    void *held[NBLOCKS]; int nh = 0;                   /* random stress against a simple model */
    for (int it = 0; it < 200000; it++) {
        if ((rnd(0, 1) || !nh) && nh < NBLOCKS) {
            void *b = pool_alloc(&p);
            assert(b);
            for (int i = 0; i < nh; i++) assert(held[i] != b);   /* never handed out twice */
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
