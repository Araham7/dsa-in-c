/* Problem 28: Bina kisi library map ke HashMap design karo (LeetCode 706 API):
 *     put(key, value), get(key) -> value ya -1, remove(key)
 *     keys aur values 0 .. 1,000,000 mein
 * PRIME sankhya ke buckets ke saath separate chaining (yahan 769, jaan-boojhkar chhota taaki
 * chains dikhein) aur free list se liye nodes, taaki hataye nodes free karke
 * dobara malloc karne ke bajaye dobara use hon (ek aam embedded trick).
 * Size 1,000,001 ke direct-address array se jaancha gaya.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "rnd.h"

#define BUCKETS 769
typedef struct Node { int key, val; struct Node *next; } Node;
typedef struct { Node *b[BUCKETS]; Node *free_list; Node *blocks[64]; int nblocks, block_used; } MyHashMap;

static Node *new_node(MyHashMap *m)
{
    if (m->free_list) { Node *n = m->free_list; m->free_list = n->next; return n; }
    if (m->nblocks == 0 || m->block_used == 1024) {        /* nodes ek baar mein 1024 allocate karo */
        m->blocks[m->nblocks++] = malloc(1024 * sizeof(Node));
        m->block_used = 0;
    }
    return &m->blocks[m->nblocks - 1][m->block_used++];
}

MyHashMap *mhm_create(void) { return calloc(1, sizeof(MyHashMap)); }

void mhm_put(MyHashMap *m, int key, int val)
{
    Node **head = &m->b[key % BUCKETS];
    for (Node *p = *head; p; p = p->next) if (p->key == key) { p->val = val; return; }
    Node *n = new_node(m);
    n->key = key; n->val = val; n->next = *head; *head = n;
}

int mhm_get(const MyHashMap *m, int key)
{
    for (Node *p = m->b[key % BUCKETS]; p; p = p->next) if (p->key == key) return p->val;
    return -1;
}

void mhm_remove(MyHashMap *m, int key)
{
    for (Node **link = &m->b[key % BUCKETS]; *link; link = &(*link)->next)
        if ((*link)->key == key) {
            Node *d = *link;
            *link = d->next;
            d->next = m->free_list; m->free_list = d;      /* recycle karo */
            return;
        }
}

void mhm_free(MyHashMap *m) { for (int i = 0; i < m->nblocks; i++) free(m->blocks[i]); free(m); }

int main(void)
{
    MyHashMap *m = mhm_create();
    mhm_put(m, 1, 1); mhm_put(m, 2, 2);
    assert(mhm_get(m, 1) == 1 && mhm_get(m, 3) == -1);
    mhm_put(m, 2, 1); assert(mhm_get(m, 2) == 1);
    mhm_remove(m, 2); assert(mhm_get(m, 2) == -1);
    mhm_free(m);

    m = mhm_create();
    int *ref = malloc(1000001 * sizeof(int));
    for (int i = 0; i <= 1000000; i++) ref[i] = -1;
    int keys[3000];
    for (int i = 0; i < 3000; i++) keys[i] = rnd(0, 1000000);   /* ek pool taaki keys dohraayein */
    for (int t = 0; t < 200000; t++) {
        int k = keys[rnd(0, 2999)], op = rnd(0, 2);
        if (op == 0) { int v = rnd(0, 1000000); mhm_put(m, k, v); ref[k] = v; }
        else if (op == 1) { mhm_remove(m, k); ref[k] = -1; }
        else assert(mhm_get(m, k) == ref[k]);
    }
    printf("p28 OK (node blocks allocated: %d)\n", m->nblocks);
    free(ref);
    mhm_free(m);
    return 0;
}
