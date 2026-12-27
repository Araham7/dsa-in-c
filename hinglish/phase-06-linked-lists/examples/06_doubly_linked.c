/*
 * 06_doubly_linked.c
 * ------------------
 * Topic : Doubly linked list - har node apna PICHHLA aur AGLA node jaanta hai.
 *
 *   NULL <--[prev| 10 |next]<-->[prev| 20 |next]<-->[prev| 30 |next]--> NULL
 *            head                                    tail
 *
 * Fayde : peeche chalo; node ka pointer ho to use O(1) mein delete karo
 *         (uska predecessor dhoondhne ki zaroorat nahi); dono siron par O(1) operations.
 * Keemat : har node par ek extra pointer, aur har insert/delete par DO links theek karne.
 *
 * Node x delete karo (x ke padosi p aur n hain):
 *   p->next = n;    n->prev = p;    free(x)     (+ agar x kisi sire par tha to head/tail theek karo)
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

/* node x ke theek baad v insert karo */
void insert_after(DList *l, DNode *x, int v)
{
    DNode *n = dnew(v);
    n->prev = x;
    n->next = x->next;
    if (x->next) x->next->prev = n; else l->tail = n;   /* x tail tha */
    x->next = n;
    l->size++;
}

/* pehle se pakde node ka O(1) removal */
void remove_node(DList *l, DNode *x)
{
    if (x->prev) x->prev->next = x->next; else l->head = x->next;
    if (x->next) x->next->prev = x->prev; else l->tail = x->prev;
    free(x);
    l->size--;
}

void check(const DList *l)              /* dono dishaon mein har link verify karo */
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

    remove_node(&l, l.head->next->next);           /* 20 hatao, O(1) */
    remove_node(&l, l.head);                       /* head hatao */
    remove_node(&l, l.tail);                       /* tail hatao */
    check(&l);
    assert(l.size == 2 && l.head->data == 15 && l.tail->data == 30);
    while (l.head) remove_node(&l, l.head);
    assert(l.tail == NULL && l.size == 0);
    return 0;
}
