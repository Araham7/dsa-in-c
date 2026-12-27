/*
 * 06_doubly_linked.c
 * ------------------
 * বিষয় : Doubly linked list - প্রতিটি node তার আগের আর পরের node জানে।
 *
 *   NULL <--[prev| 10 |next]<-->[prev| 20 |next]<-->[prev| 30 |next]--> NULL
 *            head                                    tail
 *
 * লাভ : পেছনে হাঁটো; node-এর পয়েন্টার থাকলে O(1)-এ delete করো
 *         (predecessor খুঁজতে হয় না); দুই প্রান্তে O(1) অপারেশন।
 * খরচ : প্রতি node-এ একটি বাড়তি পয়েন্টার, আর প্রতিটি insert/delete-এ দুটি link ঠিক করা।
 *
 * Node x delete করো (x-এর প্রতিবেশী p আর n):
 *   p->next = n;    n->prev = p;    free(x)     (+ x কোনো প্রান্তে থাকলে head/tail ঠিক করো)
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

/* node x-এর ঠিক পরে v insert করো */
void insert_after(DList *l, DNode *x, int v)
{
    DNode *n = dnew(v);
    n->prev = x;
    n->next = x->next;
    if (x->next) x->next->prev = n; else l->tail = n;   /* x ছিল tail */
    x->next = n;
    l->size++;
}

/* আগে থেকে ধরা node-এর O(1) অপসারণ */
void remove_node(DList *l, DNode *x)
{
    if (x->prev) x->prev->next = x->next; else l->head = x->next;
    if (x->next) x->next->prev = x->prev; else l->tail = x->prev;
    free(x);
    l->size--;
}

void check(const DList *l)              /* দুই দিকে প্রতিটি link যাচাই করো */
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

    remove_node(&l, l.head->next->next);           /* 20 সরাও, O(1) */
    remove_node(&l, l.head);                       /* head সরাও */
    remove_node(&l, l.tail);                       /* tail সরাও */
    check(&l);
    assert(l.size == 2 && l.head->data == 15 && l.tail->data == 30);
    while (l.head) remove_node(&l, l.head);
    assert(l.tail == NULL && l.size == 0);
    return 0;
}
