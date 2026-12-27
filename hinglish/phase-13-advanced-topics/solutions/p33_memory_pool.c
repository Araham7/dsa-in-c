/* Problem 33: Linked structure ke nodes ke liye FIXED-SIZE block allocator ("memory pool"):
 *             O(1) mein pool_alloc() / pool_free(), koi fragmentation nahi, poore pool ke liye
 *             ek malloc. Free blocks apni hi memory se jude hain
 *             (free block ke pehle bytes agla free pointer rakhte hain).
 * Phir use use karo: linked-list STACK jiske nodes pool se aate hain.
 * Checks: live blocks kabhi overlap nahi karte (har ek apna pattern rakhta hai jo bachna chahiye),
 * khatam hone par NULL return hota hai, free blocks dobara use hote hain, counts consistent hain,
 * aur pool-backed stack array stack se match karta hai.
 */
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

typedef struct { unsigned char *mem; void *free_list; size_t bsize; int nblocks, nfree; } Pool;

void pool_init(Pool *p, size_t bsize, int n)
{
    if (bsize < sizeof(void *)) bsize = sizeof(void *);
    bsize = (bsize + sizeof(max_align_t) - 1) / sizeof(max_align_t) * sizeof(max_align_t);   /* alignment banaye rakho */
    p->bsize = bsize; p->nblocks = p->nfree = n;
    p->mem = malloc(bsize * n);
    p->free_list = NULL;
    for (int i = n - 1; i >= 0; i--) { void *b = p->mem + i * bsize; *(void **)b = p->free_list; p->free_list = b; }
}
void *pool_alloc(Pool *p) { void *b = p->free_list; if (!b) return NULL; p->free_list = *(void **)b; p->nfree--; return b; }
void pool_free(Pool *p, void *b) { *(void **)b = p->free_list; p->free_list = b; p->nfree++; }
void pool_destroy(Pool *p) { free(p->mem); }

typedef struct SNode { int val; struct SNode *next; } SNode;

int main(void)
{
    Pool p;
    pool_init(&p, 40, 100);
    unsigned char *live[100];
    int tag[100], nl = 0;
    for (int op = 0; op < 200000; op++) {
        if (rnd(0, 1) && nl < 100) {
            unsigned char *b = pool_alloc(&p);
            assert(b && b >= p.mem && b < p.mem + p.bsize * 100 && (b - p.mem) % p.bsize == 0);
            tag[nl] = rnd(0, 255); memset(b, tag[nl], 40); live[nl++] = b;
        } else if (nl) {
            int i = rnd(0, nl - 1);
            for (int j = 0; j < 40; j++) assert(live[i][j] == tag[i]);   /* kisi ne ise overwrite nahi kiya */
            pool_free(&p, live[i]);
            live[i] = live[nl - 1]; tag[i] = tag[nl - 1]; nl--;
        }
        assert(p.nfree == 100 - nl);
        if (nl == 100) assert(pool_alloc(&p) == NULL);
    }
    while (nl) pool_free(&p, live[--nl]);
    pool_destroy(&p);

    Pool np;                                           /* pool-backed stack */
    pool_init(&np, sizeof(SNode), 1000);
    SNode *top = NULL;
    int ref[1000], n = 0;
    for (int op = 0; op < 100000; op++) {
        if (rnd(0, 2) && n < 1000) { SNode *s = pool_alloc(&np); s->val = rnd(0, 1 << 20); s->next = top; top = s; ref[n++] = s->val; }
        else if (n) { assert(top->val == ref[--n]); SNode *s = top; top = top->next; pool_free(&np, s); }
    }
    assert(np.nfree == 1000 - n);
    pool_destroy(&np);
    printf("p33 OK\n");
    return 0;
}
