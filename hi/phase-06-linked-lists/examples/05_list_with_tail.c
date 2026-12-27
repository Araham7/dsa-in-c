/*
 * 05_list_with_tail.c
 * -------------------
 * विषय : List को HEAD, TAIL और SIZE वाले struct में लपेटना।
 *
 *   List { head, tail, size }
 *   head --> [a] --> [b] --> [c] --> NULL
 *                             ^
 *                            tail
 *
 * अब append O(1) है (अंत तक चलना नहीं) और लंबाई O(1) है।
 * लागत: हर ऑपरेशन को tail और size सही रखना चाहिए - ख़ासकर जब
 * list ख़ाली हो (tail = NULL) या उसे पहला node मिले (tail = head)।
 * O(1) push_back + O(1) pop_front वाली list ठीक एक QUEUE है (Phase 7)।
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
    if (l->tail) l->tail->next = n;   /* वर्तमान आख़िरी node के बाद जोड़ें */
    else l->head = n;                 /* ख़ाली list: n head भी है */
    l->tail = n;
    l->size++;
}

void push_front(List *l, int v)
{
    Node *n = new_node(v);
    n->next = l->head;
    l->head = n;
    if (!l->tail) l->tail = n;        /* पहला node आख़िरी भी है */
    l->size++;
}

int pop_front(List *l, int *out)
{
    if (!l->head) return 0;
    Node *t = l->head;
    *out = t->data;
    l->head = t->next;
    if (!l->head) l->tail = NULL;     /* ख़ाली हो गई: tail लटकना नहीं चाहिए! */
    free(t);
    l->size--;
    return 1;
}

void list_free(List *l) { free_list(&l->head); l->tail = NULL; l->size = 0; }

int main(void)
{
    List q;
    list_init(&q);
    for (int i = 1; i <= 5; i++) push_back(&q, i * 10);    /* हर एक O(1) */
    push_front(&q, 0);
    assert(q.size == 6 && q.head->data == 0 && q.tail->data == 50);

    int v;
    printf("queue order: ");
    while (pop_front(&q, &v)) printf("%d ", v);            /* पहले आया, पहले गया */
    printf("\n");
    assert(q.head == NULL && q.tail == NULL && q.size == 0);

    push_back(&q, 7);                                      /* ख़ाली होने के बाद फिर काम करता है */
    assert(q.head == q.tail && q.head->data == 7);
    list_free(&q);
    return 0;
}
