/*
 * 18_lru_cache_preview.c
 * ----------------------
 * Topic : LRU (Least Recently Used) cache - asli duniya ki doubly linked list.
 *
 * Cache zyada se zyada CAP items rakhta hai. Bhar jaane par, woh item nikaalo jo
 * SABSE KAM haal mein use hua. Har get/put O(1) hona chahiye:
 *   - use ke kram mein DOUBLY linked list: sabse haal ka aage
 *   - ek lookup table key -> node (yahan saadhaaran array kyunki keys chhoti hain;
 *     Phase 8 kisi bhi key ke liye hash table use karta hai)
 * get(k): node dhoondho, use aage le jao.
 * put(k): update + aage le jao, ya aage insert; agar capacity se zyada,
 *         PEECHE ka node hatao (sabse kam haal ka).
 * Sentinel head/tail nodes saare NULL checks hata dete hain.
 */

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define MAXKEY 1000

typedef struct lnode { int key, val; struct lnode *prev, *next; } LNode;

typedef struct {
    int cap, size;
    LNode head, tail;              /* sentinels: head.next = sabse haal ka, tail.prev = sabse purana */
    LNode *where[MAXKEY];          /* key -> node (na ho to NULL) */
} LRU;

static void unlink_node(LNode *n) { n->prev->next = n->next; n->next->prev = n->prev; }
static void push_front(LRU *c, LNode *n)
{
    n->next = c->head.next; n->prev = &c->head;
    c->head.next->prev = n; c->head.next = n;
}

void lru_init(LRU *c, int cap)
{
    c->cap = cap; c->size = 0;
    c->head.next = &c->tail; c->tail.prev = &c->head;
    c->head.prev = c->tail.next = NULL;
    for (int i = 0; i < MAXKEY; i++) c->where[i] = NULL;
}

int lru_get(LRU *c, int key)
{
    LNode *n = c->where[key];
    if (!n) return -1;
    unlink_node(n); push_front(c, n);            /* ab sabse haal ka */
    return n->val;
}

void lru_put(LRU *c, int key, int val)
{
    LNode *n = c->where[key];
    if (n) { n->val = val; unlink_node(n); push_front(c, n); return; }
    if (c->size == c->cap) {                     /* sabse kam haal mein use hua nikaalo */
        LNode *old = c->tail.prev;
        unlink_node(old);
        c->where[old->key] = NULL;
        free(old);
        c->size--;
    }
    n = malloc(sizeof *n);
    if (!n) exit(1);
    n->key = key; n->val = val;
    push_front(c, n);
    c->where[key] = n;
    c->size++;
}

void lru_free(LRU *c)
{
    LNode *n = c->head.next;
    while (n != &c->tail) { LNode *nx = n->next; free(n); n = nx; }
}

int main(void)
{
    static LRU c;
    lru_init(&c, 2);
    lru_put(&c, 1, 1);
    lru_put(&c, 2, 2);
    assert(lru_get(&c, 1) == 1);      /* ab kram: 1, 2 */
    lru_put(&c, 3, 3);                /* 2 nikaalta hai (sabse purana) */
    assert(lru_get(&c, 2) == -1);
    lru_put(&c, 4, 4);                /* 1 nikaalta hai */
    assert(lru_get(&c, 1) == -1 && lru_get(&c, 3) == 3 && lru_get(&c, 4) == 4);
    printf("LRU behaves as expected\n");
    lru_free(&c);
    return 0;
}
