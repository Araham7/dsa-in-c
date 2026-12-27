/*
 * 06_doubly_linked.c
 * ------------------
 * Topic : Doubly linked list - every node knows its PREVIOUS and NEXT node.
 *
 *   NULL <--[prev| 10 |next]<-->[prev| 20 |next]<-->[prev| 30 |next]--> NULL
 *            head                                    tail
 *
 * Gains : walk backwards; delete a node in O(1) when you hold a pointer to it
 *         (no need to search for its predecessor); O(1) operations at both ends.
 * Cost  : an extra pointer per node, and TWO links to fix on every insert/delete.
 *
 * Delete node x (x has neighbours p and n):
 *   p->next = n;    n->prev = p;    free(x)     (+ fix head/tail if x was at an end)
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

/* insert v right after node x */
void insert_after(DList *l, DNode *x, int v)
{
    DNode *n = dnew(v);
    n->prev = x;
    n->next = x->next;
    if (x->next) x->next->prev = n; else l->tail = n;   /* x was the tail */
    x->next = n;
    l->size++;
}

/* O(1) removal of a node we already hold */
void remove_node(DList *l, DNode *x)
{
    if (x->prev) x->prev->next = x->next; else l->head = x->next;
    if (x->next) x->next->prev = x->prev; else l->tail = x->prev;
    free(x);
    l->size--;
}

void check(const DList *l)              /* verify every link in both directions */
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

    remove_node(&l, l.head->next->next);           /* remove 20, O(1) */
    remove_node(&l, l.head);                       /* remove head */
    remove_node(&l, l.tail);                       /* remove tail */
    check(&l);
    assert(l.size == 2 && l.head->data == 15 && l.tail->data == 30);
    while (l.head) remove_node(&l, l.head);
    assert(l.tail == NULL && l.size == 0);
    return 0;
}
