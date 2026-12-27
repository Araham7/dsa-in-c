/*
 * 02_insert_operations.c
 * ----------------------
 * Topic : Nodes insert karna. HEAD badal sakne wale functions Node **head lete hain
 *         (Phase 0, section 8): unhe caller ka pointer badalna hota hai.
 *
 *   head par insert     O(1)   new->next = head; head = new
 *   tail par insert     O(n)   aakhri node tak chalo (tail pointer ke saath O(1), example 05)
 *   position par insert O(n)   node pos-1 tak chalo, phir jodo
 *   sorted mein insert  O(n)   tab tak chalo jab tak agli value badi na ho
 *
 *   10 ke baad 15 insert:
 *     [10]-->[20]        naya [15]
 *     step 1: new->next = prev->next     [15]-->[20]
 *     step 2: prev->next = new           [10]-->[15]-->[20]
 *   KRAM MAAYNE RAKHTA HAI: step 2 pehle karne se baaki list kho jaati hai.
 */

#include <assert.h>
#include "list_util.h"

void push_front(Node **head, int v)
{
    Node *n = new_node(v);
    n->next = *head;          /* naya node purane pehle node ki taraf point karta hai */
    *head = n;                /* caller ka head ab naye node ki taraf point karta hai */
}

void push_back(Node **head, int v)
{
    Node *n = new_node(v);
    if (*head == NULL) { *head = n; return; }      /* khaali list: naya node HI head hai */
    Node *cur = *head;
    while (cur->next) cur = cur->next;            /* aakhri node dhoondho */
    cur->next = n;
}

/* aise insert karo ki naya node index pos par aaye (0 = aage). pos galat ho to 0 return */
int insert_at(Node **head, int pos, int v)
{
    if (pos < 0) return 0;
    if (pos == 0) { push_front(head, v); return 1; }
    Node *prev = *head;
    for (int i = 0; prev && i < pos - 1; i++) prev = prev->next;   /* gap se pehle ka node */
    if (!prev) return 0;                                          /* list bahut chhoti */
    Node *n = new_node(v);
    n->next = prev->next;     /* kadam 1 */
    prev->next = n;           /* kadam 2 */
    return 1;
}

/* Pointer-to-pointer trick: 'link' us pointer ki taraf point karta hai jise hamein
   badalna pad sakta hai (pehle khud head, phir kisi node ka next field). Aage insert karne
   ke liye koi special case nahi! */
void insert_sorted(Node **head, int v)
{
    Node **link = head;
    while (*link && (*link)->data < v) link = &(*link)->next;
    Node *n = new_node(v);
    n->next = *link;
    *link = n;
}

int main(void)
{
    Node *h = NULL;
    push_back(&h, 20);         /* 20 */
    push_front(&h, 10);        /* 10 20 */
    push_back(&h, 40);         /* 10 20 40 */
    insert_at(&h, 2, 30);      /* 10 20 30 40 */
    insert_at(&h, 0, 5);       /* 5 10 20 30 40 */
    insert_at(&h, 5, 50);      /* 5 10 20 30 40 50 (aakhir mein) */
    assert(!insert_at(&h, 9, 99));
    print_list(h);
    int e1[] = {5, 10, 20, 30, 40, 50};
    assert(equals_array(h, e1, 6));
    free_list(&h);

    int vals[] = {7, 3, 9, 1, 5, 3};
    for (int i = 0; i < 6; i++) insert_sorted(&h, vals[i]);
    print_list(h);
    int e2[] = {1, 3, 3, 5, 7, 9};
    assert(equals_array(h, e2, 6));
    free_list(&h);
    return 0;
}
