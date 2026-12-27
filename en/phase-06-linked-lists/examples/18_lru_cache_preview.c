/*
 * 18_lru_cache_preview.c
 * ----------------------
 * Topic : LRU (Least Recently Used) cache - a real-world doubly linked list.
 *
 * A cache holds at most CAP items. When full, evict the item that was used
 * LEAST recently. Every get/put must be O(1):
 *   - a DOUBLY linked list in usage order: most recent at the front
 *   - a lookup table key -> node (here a plain array because keys are small;
 *     Phase 8 uses a hash table for arbitrary keys)
 * get(k): find the node, move it to the front.
 * put(k): update + move to front, or insert at the front; if over capacity,
 *         remove the node at the BACK (least recent).
 * Sentinel head/tail nodes remove all NULL checks.
 */

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define MAXKEY 1000

typedef struct lnode { int key, val; struct lnode *prev, *next; } LNode;

typedef struct {
    int cap, size;
    LNode head, tail;              /* sentinels: head.next = most recent, tail.prev = least recent */
    LNode *where[MAXKEY];          /* key -> node (NULL if absent) */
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
    unlink_node(n); push_front(c, n);            /* now the most recent */
    return n->val;
}

void lru_put(LRU *c, int key, int val)
{
    LNode *n = c->where[key];
    if (n) { n->val = val; unlink_node(n); push_front(c, n); return; }
    if (c->size == c->cap) {                     /* evict the least recently used */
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
    assert(lru_get(&c, 1) == 1);      /* order now: 1, 2 */
    lru_put(&c, 3, 3);                /* evicts 2 (least recent) */
    assert(lru_get(&c, 2) == -1);
    lru_put(&c, 4, 4);                /* evicts 1 */
    assert(lru_get(&c, 1) == -1 && lru_get(&c, 3) == 3 && lru_get(&c, 4) == 4);
    printf("LRU behaves as expected\n");
    lru_free(&c);
    return 0;
}
