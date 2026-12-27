/*
 * 18_lru_cache_preview.c
 * ----------------------
 * विषय : LRU (Least Recently Used) cache - असली दुनिया की doubly linked list।
 *
 * Cache अधिकतम CAP वस्तुएँ रखता है। भर जाने पर, वह वस्तु निकालें जो
 * सबसे कम हाल में इस्तेमाल हुई। हर get/put O(1) होना चाहिए:
 *   - उपयोग के क्रम में DOUBLY linked list: सबसे हाल का आगे
 *   - एक lookup तालिका key -> node (यहाँ साधारण ऐरे क्योंकि keys छोटी हैं;
 *     Phase 8 किसी भी key के लिए hash table इस्तेमाल करता है)
 * get(k): node खोजें, उसे आगे ले जाएँ।
 * put(k): अपडेट + आगे ले जाएँ, या आगे insert; अगर क्षमता से ज़्यादा,
 *         पीछे का node हटाएँ (सबसे कम हाल का)।
 * Sentinel head/tail nodes सभी NULL जाँचें हटा देते हैं।
 */

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define MAXKEY 1000

typedef struct lnode { int key, val; struct lnode *prev, *next; } LNode;

typedef struct {
    int cap, size;
    LNode head, tail;              /* sentinels: head.next = सबसे हाल का, tail.prev = सबसे पुराना */
    LNode *where[MAXKEY];          /* key -> node (न हो तो NULL) */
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
    unlink_node(n); push_front(c, n);            /* अब सबसे हाल का */
    return n->val;
}

void lru_put(LRU *c, int key, int val)
{
    LNode *n = c->where[key];
    if (n) { n->val = val; unlink_node(n); push_front(c, n); return; }
    if (c->size == c->cap) {                     /* सबसे कम हाल में इस्तेमाल हुई निकालें */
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
    assert(lru_get(&c, 1) == 1);      /* अब क्रम: 1, 2 */
    lru_put(&c, 3, 3);                /* 2 निकालता है (सबसे पुराना) */
    assert(lru_get(&c, 2) == -1);
    lru_put(&c, 4, 4);                /* 1 निकालता है */
    assert(lru_get(&c, 1) == -1 && lru_get(&c, 3) == 3 && lru_get(&c, 4) == 4);
    printf("LRU behaves as expected\n");
    lru_free(&c);
    return 0;
}
