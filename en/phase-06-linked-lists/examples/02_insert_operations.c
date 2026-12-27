/*
 * 02_insert_operations.c
 * ----------------------
 * Topic : Inserting nodes. Functions that may change the HEAD take Node **head
 *         (Phase 0, section 8): they must modify the caller's pointer.
 *
 *   insert at head      O(1)   new->next = head; head = new
 *   insert at tail      O(n)   walk to the last node (O(1) with a tail pointer, example 05)
 *   insert at position  O(n)   walk to node pos-1, then link
 *   insert into sorted  O(n)   walk until the next value is bigger
 *
 *   insert 15 after 10:
 *     [10]-->[20]        new [15]
 *     step 1: new->next = prev->next     [15]-->[20]
 *     step 2: prev->next = new           [10]-->[15]-->[20]
 *   ORDER MATTERS: doing step 2 first loses the rest of the list.
 */

#include <assert.h>
#include "list_util.h"

void push_front(Node **head, int v)
{
    Node *n = new_node(v);
    n->next = *head;          /* new node points to the old first node */
    *head = n;                /* caller's head now points to the new node */
}

void push_back(Node **head, int v)
{
    Node *n = new_node(v);
    if (*head == NULL) { *head = n; return; }      /* empty list: new node IS the head */
    Node *cur = *head;
    while (cur->next) cur = cur->next;            /* find the last node */
    cur->next = n;
}

/* insert so that the new node ends up at index pos (0 = front). returns 0 if pos is invalid */
int insert_at(Node **head, int pos, int v)
{
    if (pos < 0) return 0;
    if (pos == 0) { push_front(head, v); return 1; }
    Node *prev = *head;
    for (int i = 0; prev && i < pos - 1; i++) prev = prev->next;   /* node before the gap */
    if (!prev) return 0;                                          /* list too short */
    Node *n = new_node(v);
    n->next = prev->next;     /* step 1 */
    prev->next = n;           /* step 2 */
    return 1;
}

/* The pointer-to-pointer trick: 'link' points at the pointer we may need to
   change (first the head itself, then some node's next field). No special case
   for inserting at the front! */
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
    insert_at(&h, 5, 50);      /* 5 10 20 30 40 50 (at the end) */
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
