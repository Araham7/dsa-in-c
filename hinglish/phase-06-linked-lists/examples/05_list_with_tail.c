/*
 * 05_list_with_tail.c
 * -------------------
 * Topic : List ko HEAD, TAIL aur SIZE wale struct mein lapetna.
 *
 *   List { head, tail, size }
 *   head --> [a] --> [b] --> [c] --> NULL
 *                             ^
 *                            tail
 *
 * Ab append O(1) hai (aakhir tak chalna nahi) aur length O(1) hai.
 * Keemat: har operation ko tail aur size sahi rakhna chahiye - khaas taur par jab
 * list khaali ho (tail = NULL) ya use pehla node mile (tail = head).
 * O(1) push_back + O(1) pop_front wali list theek ek QUEUE hai (Phase 7).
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
    if (l->tail) l->tail->next = n;   /* current aakhri node ke baad jodo */
    else l->head = n;                 /* khaali list: n head bhi hai */
    l->tail = n;
    l->size++;
}

void push_front(List *l, int v)
{
    Node *n = new_node(v);
    n->next = l->head;
    l->head = n;
    if (!l->tail) l->tail = n;        /* pehla node aakhri bhi hai */
    l->size++;
}

int pop_front(List *l, int *out)
{
    if (!l->head) return 0;
    Node *t = l->head;
    *out = t->data;
    l->head = t->next;
    if (!l->head) l->tail = NULL;     /* khaali ho gayi: tail latakna nahi chahiye! */
    free(t);
    l->size--;
    return 1;
}

void list_free(List *l) { free_list(&l->head); l->tail = NULL; l->size = 0; }

int main(void)
{
    List q;
    list_init(&q);
    for (int i = 1; i <= 5; i++) push_back(&q, i * 10);    /* har ek O(1) */
    push_front(&q, 0);
    assert(q.size == 6 && q.head->data == 0 && q.tail->data == 50);

    int v;
    printf("queue order: ");
    while (pop_front(&q, &v)) printf("%d ", v);            /* pehle aaya, pehle gaya */
    printf("\n");
    assert(q.head == NULL && q.tail == NULL && q.size == 0);

    push_back(&q, 7);                                      /* khaali hone ke baad phir kaam karta hai */
    assert(q.head == q.tail && q.head->data == 7);
    list_free(&q);
    return 0;
}
