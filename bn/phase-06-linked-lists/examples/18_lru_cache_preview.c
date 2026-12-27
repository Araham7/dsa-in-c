/*
 * 18_lru_cache_preview.c
 * ----------------------
 * বিষয় : LRU (Least Recently Used) cache - বাস্তব জগতের doubly linked list।
 *
 * Cache সর্বোচ্চ CAP-টি বস্তু রাখে। ভরে গেলে সেই বস্তু সরাও যা
 * সবচেয়ে কম সম্প্রতি ব্যবহৃত। প্রতিটি get/put O(1) হতে হবে:
 *   - ব্যবহারের ক্রমে DOUBLY linked list: সাম্প্রতিকতম সামনে
 *   - একটি lookup টেবিল key -> node (এখানে সাধারণ অ্যারে কারণ key ছোট;
 *     Phase 8 যেকোনো key-তে hash table ব্যবহার করে)
 * get(k): node খোঁজো, সামনে আনো।
 * put(k): আপডেট + সামনে আনো, বা সামনে insert; ক্ষমতা ছাড়ালে
 *         পেছনের node সরাও (সবচেয়ে পুরোনো)।
 * Sentinel head/tail node সব NULL যাচাই সরিয়ে দেয়।
 */

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define MAXKEY 1000

typedef struct lnode { int key, val; struct lnode *prev, *next; } LNode;

typedef struct {
    int cap, size;
    LNode head, tail;              /* sentinel: head.next = সাম্প্রতিকতম, tail.prev = পুরোনোতম */
    LNode *where[MAXKEY];          /* key -> node (না থাকলে NULL) */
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
    unlink_node(n); push_front(c, n);            /* এখন সাম্প্রতিকতম */
    return n->val;
}

void lru_put(LRU *c, int key, int val)
{
    LNode *n = c->where[key];
    if (n) { n->val = val; unlink_node(n); push_front(c, n); return; }
    if (c->size == c->cap) {                     /* সবচেয়ে কম সম্প্রতি ব্যবহৃতটা সরাও */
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
    assert(lru_get(&c, 1) == 1);      /* এখন ক্রম: 1, 2 */
    lru_put(&c, 3, 3);                /* 2 সরায় (পুরোনোতম) */
    assert(lru_get(&c, 2) == -1);
    lru_put(&c, 4, 4);                /* 1 সরায় */
    assert(lru_get(&c, 1) == -1 && lru_get(&c, 3) == 3 && lru_get(&c, 4) == 4);
    printf("LRU behaves as expected\n");
    lru_free(&c);
    return 0;
}
