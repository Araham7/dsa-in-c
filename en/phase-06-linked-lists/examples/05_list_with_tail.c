/*
 * 05_list_with_tail.c
 * -------------------
 * Topic : Wrapping the list in a struct with HEAD, TAIL and SIZE.
 *
 *   List { head, tail, size }
 *   head --> [a] --> [b] --> [c] --> NULL
 *                             ^
 *                            tail
 *
 * Now append is O(1) (no walk to the end) and length is O(1).
 * The price: every operation must keep tail and size correct - especially when
 * the list becomes empty (tail = NULL) or gets its first node (tail = head).
 * A list with O(1) push_back + O(1) pop_front is exactly a QUEUE (Phase 7).
 */

#include <assert.h>
#include "list_util.h"

typedef struct {
    Node *head, *tail;
    int size;
} List;

void list_init(List *l) { l->head = l->tail = NULL; l->size = 0; }

void push_back(List *l, int v)
{
    Node *n = new_node(v);
    if (l->tail) l->tail->next = n;   /* link after the current last node */
    else l->head = n;                 /* empty list: n is also the head */
    l->tail = n;
    l->size++;
}

void push_front(List *l, int v)
{
    Node *n = new_node(v);
    n->next = l->head;
    l->head = n;
    if (!l->tail) l->tail = n;        /* first node is also the last */
    l->size++;
}

int pop_front(List *l, int *out)
{
    if (!l->head) return 0;
    Node *t = l->head;
    *out = t->data;
    l->head = t->next;
    if (!l->head) l->tail = NULL;     /* became empty: tail must not dangle! */
    free(t);
    l->size--;
    return 1;
}

void list_free(List *l) { free_list(&l->head); l->tail = NULL; l->size = 0; }

int main(void)
{
    List q;
    list_init(&q);
    for (int i = 1; i <= 5; i++) push_back(&q, i * 10);    /* O(1) each */
    push_front(&q, 0);
    assert(q.size == 6 && q.head->data == 0 && q.tail->data == 50);

    int v;
    printf("queue order: ");
    while (pop_front(&q, &v)) printf("%d ", v);            /* first in, first out */
    printf("\n");
    assert(q.head == NULL && q.tail == NULL && q.size == 0);

    push_back(&q, 7);                                      /* works again after emptying */
    assert(q.head == q.tail && q.head->data == 7);
    list_free(&q);
    return 0;
}
