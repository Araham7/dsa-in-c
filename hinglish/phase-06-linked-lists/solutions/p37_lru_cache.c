/* Problem 37: get(key) / put(key, value) wala LRU cache, har ek O(1).
 *   sentinels wali doubly linked list (sabse haal ka aage)
 *   + key -> node table (seedha array, keys 0..9999)
 * Ek dheeme reference se verify kiya jo (key, value, last_used_time) rakhta hai
 * aur sabse purana time scan karke nikaalta hai.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define MAXK 10000
typedef struct ln { int key, val; struct ln *prev, *next; } LN;
typedef struct { int cap, size; LN head, tail; LN *map[MAXK]; } LRU;

static void detach(LN *n) { n->prev->next = n->next; n->next->prev = n->prev; }
static void to_front(LRU *c, LN *n) { n->next = c->head.next; n->prev = &c->head; c->head.next->prev = n; c->head.next = n; }

void lru_init(LRU *c, int cap) { c->cap = cap; c->size = 0; c->head.next = &c->tail; c->tail.prev = &c->head; for (int i = 0; i < MAXK; i++) c->map[i] = NULL; }
int lru_get(LRU *c, int k) { LN *n = c->map[k]; if (!n) return -1; detach(n); to_front(c, n); return n->val; }
void lru_put(LRU *c, int k, int v)
{
    LN *n = c->map[k];
    if (n) { n->val = v; detach(n); to_front(c, n); return; }
    if (c->size == c->cap) { LN *old = c->tail.prev; detach(old); c->map[old->key] = NULL; free(old); c->size--; }
    n = malloc(sizeof *n); if (!n) exit(1);
    n->key = k; n->val = v; to_front(c, n); c->map[k] = n; c->size++;
}
void lru_free(LRU *c) { LN *n = c->head.next; while (n != &c->tail) { LN *x = n->next; free(n); n = x; } }

/* dheema reference */
typedef struct { int key, val, used; } Ref;
static Ref ref[64]; static int rsize, rclock;
static int ref_get(int k) { for (int i = 0; i < rsize; i++) if (ref[i].key == k) { ref[i].used = ++rclock; return ref[i].val; } return -1; }
static void ref_put(int cap, int k, int v)
{
    for (int i = 0; i < rsize; i++) if (ref[i].key == k) { ref[i].val = v; ref[i].used = ++rclock; return; }
    if (rsize == cap) { int o = 0; for (int i = 1; i < rsize; i++) if (ref[i].used < ref[o].used) o = i; ref[o] = ref[--rsize]; }
    ref[rsize++] = (Ref){k, v, ++rclock};
}

int main(void)
{
    static LRU c;
    for (int cap = 1; cap <= 8; cap++) {
        lru_init(&c, cap);
        rsize = 0; rclock = 0;
        for (int t = 0; t < 5000; t++) {
            int k = rand() % 20;
            if (rand() % 2) assert(lru_get(&c, k) == ref_get(k));
            else { int v = rand() % 1000; lru_put(&c, k, v); ref_put(cap, k, v); }
        }
        lru_free(&c);
    }
    printf("p37 OK\n");
    return 0;
}
