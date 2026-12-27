/* उदाहरण 15: FIXED-BLOCK MEMORY POOL - allocator जो firmware सच में इस्तेमाल करता है।
 *
 * Microcontroller पर malloc: non-deterministic time, घंटों चलने के बाद FRAGMENTATION,
 * कभी-कभी बिल्कुल अनुमत नहीं (MISRA, safety standards)।
 * Pool: एक static ऐरे बराबर blocks में बँटा; free blocks एक linked
 * list बनाते हैं जो ख़ुद BLOCKS के अंदर से पिरोई है (free block अपने पहले bytes में
 * अगले free block का pointer रखता है)। alloc = head pop करें, free = वापस push करें।
 * दोनों O(1), कोई fragmentation नहीं, कोई छिपे headers नहीं, deterministic timing।
 * असल ज़िंदगी: RTOS message buffers (FreeRTOS, Zephyr mem_slab), network packet buffers,
 * game engines (bullets, particles), कोई भी "एक size के कई छोटे objects"।
 * हम जाँचते हैं: कोई block दो बार नहीं दिया, free किए blocks वापस आते हैं, double-free और
 * foreign-pointer frees पकड़े जाते हैं (debug checks), और random alloc/free stress।
 */
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <assert.h>
#include "../solutions/rnd.h"

#define BLOCK_SIZE 32                                  /* हर block में bytes (>= sizeof(void *)) */
#define NBLOCKS 64

typedef struct {
    _Alignas(max_align_t) unsigned char mem[NBLOCKS * BLOCK_SIZE];   /* static storage */
    void *free_list;
    int used;
    unsigned char in_use[NBLOCKS];                     /* सिर्फ़ debug: double free पकड़ता है */
} Pool;

void pool_init(Pool *p)
{
    p->free_list = NULL; p->used = 0;
    memset(p->in_use, 0, sizeof p->in_use);
    for (int i = NBLOCKS - 1; i >= 0; i--) {           /* हर block को free list पर पिरो दें */
        void *blk = p->mem + i * BLOCK_SIZE;
        *(void **)blk = p->free_list;
        p->free_list = blk;
    }
}

void *pool_alloc(Pool *p)
{
    if (!p->free_list) return NULL;                    /* pool ख़त्म: caller को संभालना होगा */
    void *blk = p->free_list;
    p->free_list = *(void **)blk;                      /* pop */
    p->in_use[((unsigned char *)blk - p->mem) / BLOCK_SIZE] = 1;
    p->used++;
    return blk;
}

int pool_free(Pool *p, void *blk)                      /* ग़लत free पर 0 लौटाता है */
{
    uintptr_t off = (uintptr_t)((unsigned char *)blk - p->mem);
    if ((unsigned char *)blk < p->mem || off >= sizeof p->mem || off % BLOCK_SIZE) return 0;   /* हमारा नहीं */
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
    assert(pool_alloc(&p) == NULL);                    /* ख़त्म */
    for (int i = 0; i < NBLOCKS; i++) for (int j = 0; j < BLOCK_SIZE; j++) assert(((unsigned char *)all[i])[j] == i);   /* कोई overlap नहीं */
    assert(pool_free(&p, all[5]) && !pool_free(&p, all[5]));   /* double free पकड़ा गया */
    int x;
    assert(!pool_free(&p, &x) && !pool_free(&p, (unsigned char *)all[7] + 1));   /* foreign / misaligned */
    assert(pool_alloc(&p) == all[5]);                  /* LIFO: अभी free हुआ block पहले वापस आता है */
    for (int i = 0; i < NBLOCKS; i++) pool_free(&p, all[i]);
    assert(p.used == 0);

    void *held[NBLOCKS]; int nh = 0;                   /* एक सादे model के विरुद्ध random stress */
    for (int it = 0; it < 200000; it++) {
        if ((rnd(0, 1) || !nh) && nh < NBLOCKS) {
            void *b = pool_alloc(&p);
            assert(b);
            for (int i = 0; i < nh; i++) assert(held[i] != b);   /* कभी दो बार नहीं दिया */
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
