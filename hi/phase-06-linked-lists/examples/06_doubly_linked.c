/*
 * 06_doubly_linked.c
 * ------------------
 * विषय : Doubly linked list - हर node अपना पिछला और अगला node जानता है।
 *
 *   NULL <--[prev| 10 |next]<-->[prev| 20 |next]<-->[prev| 30 |next]--> NULL
 *            head                                    tail
 *
 * लाभ : पीछे चलें; node का पॉइंटर हो तो उसे O(1) में delete करें
 *         (उसका predecessor खोजने की ज़रूरत नहीं); दोनों सिरों पर O(1) ऑपरेशन।
 * लागत : हर node पर एक अतिरिक्त पॉइंटर, और हर insert/delete पर दो links ठीक करने।
 *
 * Node x delete करें (x के पड़ोसी p और n हैं):
 *   p->next = n;    n->prev = p;    free(x)     (+ अगर x किसी सिरे पर था तो head/tail ठीक करें)
 */

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

typedef struct dnode {
    int data;
    struct dnode *prev, *next;
} DNode;

typedef struct { DNode *head, *tail; int size; } DList;

static DNode *dnew(int v)
{
    DNode *n = malloc(sizeof *n);
    if (!n) exit(1);
    n->data = v; n->prev = n->next = NULL;
    return n;
}

void push_front(DList *l, int v)
{
    DNode *n = dnew(v);
    n->next = l->head;
    if (l->head) l->head->prev = n; else l->tail = n;
    l->head = n;
    l->size++;
}

void push_back(DList *l, int v)
{
    DNode *n = dnew(v);
    n->prev = l->tail;
    if (l->tail) l->tail->next = n; else l->head = n;
    l->tail = n;
    l->size++;
}

/* node x के ठीक बाद v insert करें */
void insert_after(DList *l, DNode *x, int v)
{
    DNode *n = dnew(v);
    n->prev = x;
    n->next = x->next;
    if (x->next) x->next->prev = n; else l->tail = n;   /* x tail था */
    x->next = n;
    l->size++;
}

/* पहले से पकड़े node का O(1) removal */
void remove_node(DList *l, DNode *x)
{
    if (x->prev) x->prev->next = x->next; else l->head = x->next;
    if (x->next) x->next->prev = x->prev; else l->tail = x->prev;
    free(x);
    l->size--;
}

void check(const DList *l)              /* दोनों दिशाओं में हर link जाँचें */
{
    int count = 0;
    DNode *prev = NULL;
    for (DNode *c = l->head; c; c = c->next) { assert(c->prev == prev); prev = c; count++; }
    assert(prev == l->tail && count == l->size);
}

int main(void)
{
    DList l = {NULL, NULL, 0};
    push_back(&l, 20); push_back(&l, 30); push_front(&l, 10);
    insert_after(&l, l.head, 15);                  /* 10 15 20 30 */
    insert_after(&l, l.tail, 40);                  /* 10 15 20 30 40 */
    check(&l);

    printf("forward : ");
    for (DNode *c = l.head; c; c = c->next) printf("%d ", c->data);
    printf("\nbackward: ");
    for (DNode *c = l.tail; c; c = c->prev) printf("%d ", c->data);
    printf("\n");

    remove_node(&l, l.head->next->next);           /* 20 हटाएँ, O(1) */
    remove_node(&l, l.head);                       /* head हटाएँ */
    remove_node(&l, l.tail);                       /* tail हटाएँ */
    check(&l);
    assert(l.size == 2 && l.head->data == 15 && l.tail->data == 30);
    while (l.head) remove_node(&l, l.head);
    assert(l.tail == NULL && l.size == 0);
    return 0;
}
