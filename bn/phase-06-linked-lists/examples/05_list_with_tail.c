/*
 * 05_list_with_tail.c
 * -------------------
 * বিষয় : List-কে HEAD, TAIL আর SIZE-ওয়ালা struct-এ মোড়ানো।
 *
 *   List { head, tail, size }
 *   head --> [a] --> [b] --> [c] --> NULL
 *                             ^
 *                            tail
 *
 * এখন append O(1) (শেষ পর্যন্ত হাঁটা নয়) আর দৈর্ঘ্য O(1)।
 * মূল্য: প্রতিটি অপারেশনকে tail আর size ঠিক রাখতে হবে - বিশেষত যখন
 * list ফাঁকা হয় (tail = NULL) বা প্রথম node পায় (tail = head)।
 * O(1) push_back + O(1) pop_front-ওয়ালা list ঠিক একটি QUEUE (Phase 7)।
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
    if (l->tail) l->tail->next = n;   /* বর্তমান শেষ node-এর পরে জোড়ো */
    else l->head = n;                 /* ফাঁকা list: n-ই head */
    l->tail = n;
    l->size++;
}

void push_front(List *l, int v)
{
    Node *n = new_node(v);
    n->next = l->head;
    l->head = n;
    if (!l->tail) l->tail = n;        /* প্রথম node-ই শেষ */
    l->size++;
}

int pop_front(List *l, int *out)
{
    if (!l->head) return 0;
    Node *t = l->head;
    *out = t->data;
    l->head = t->next;
    if (!l->head) l->tail = NULL;     /* ফাঁকা হয়ে গেছে: tail ঝুলে থাকা চলবে না! */
    free(t);
    l->size--;
    return 1;
}

void list_free(List *l) { free_list(&l->head); l->tail = NULL; l->size = 0; }

int main(void)
{
    List q;
    list_init(&q);
    for (int i = 1; i <= 5; i++) push_back(&q, i * 10);    /* প্রতিটি O(1) */
    push_front(&q, 0);
    assert(q.size == 6 && q.head->data == 0 && q.tail->data == 50);

    int v;
    printf("queue order: ");
    while (pop_front(&q, &v)) printf("%d ", v);            /* আগে এলে আগে যায় */
    printf("\n");
    assert(q.head == NULL && q.tail == NULL && q.size == 0);

    push_back(&q, 7);                                      /* ফাঁকা হওয়ার পর আবার কাজ করে */
    assert(q.head == q.tail && q.head->data == 7);
    list_free(&q);
    return 0;
}
