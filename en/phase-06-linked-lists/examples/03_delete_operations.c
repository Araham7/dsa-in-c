/*
 * 03_delete_operations.c
 * ----------------------
 * Topic : Deleting nodes WITHOUT leaking memory or breaking the chain.
 *
 *   delete the node after prev:
 *     victim = prev->next
 *     prev->next = victim->next     (bypass it)
 *     free(victim)                  (only AFTER we no longer need victim->next)
 *
 *   [10]-->[20]-->[30]     delete 20:   [10]------->[30]      free([20])
 *
 * Deleting the HEAD is the special case: the caller's head pointer must change,
 * so these functions take Node **head.
 */

#include <assert.h>
#include "list_util.h"

int pop_front(Node **head, int *out)
{
    if (!*head) return 0;                 /* empty */
    Node *victim = *head;
    *head = victim->next;
    if (out) *out = victim->data;
    free(victim);
    return 1;
}

int pop_back(Node **head, int *out)
{
    if (!*head) return 0;
    if (!(*head)->next) return pop_front(head, out);    /* only one node */
    Node *cur = *head;
    while (cur->next->next) cur = cur->next;            /* stop at the second-last */
    if (out) *out = cur->next->data;
    free(cur->next);
    cur->next = NULL;
    return 1;
}

/* delete the FIRST node with value v (classic version with prev pointer) */
int delete_value(Node **head, int v)
{
    Node *prev = NULL, *cur = *head;
    while (cur && cur->data != v) { prev = cur; cur = cur->next; }
    if (!cur) return 0;                  /* not found */
    if (prev) prev->next = cur->next;    /* middle or end */
    else *head = cur->next;              /* it was the head */
    free(cur);
    return 1;
}

/* delete ALL nodes with value v - pointer-to-pointer version: no prev, no special case */
int delete_all(Node **head, int v)
{
    int removed = 0;
    Node **link = head;
    while (*link) {
        if ((*link)->data == v) {
            Node *victim = *link;
            *link = victim->next;        /* whoever pointed at victim now skips it */
            free(victim);
            removed++;
        } else {
            link = &(*link)->next;
        }
    }
    return removed;
}

/* delete the node at index pos (0-based); returns 0 if there is no such node */
int delete_at(Node **head, int pos)
{
    if (pos < 0) return 0;
    Node **link = head;
    for (int i = 0; i < pos && *link; i++) link = &(*link)->next;   /* link -> pointer to node pos */
    if (!*link) return 0;                /* list shorter than pos + 1 */
    Node *victim = *link;
    *link = victim->next;
    free(victim);
    return 1;
}

int main(void)
{
    int a[] = {3, 1, 3, 4, 3, 5, 3};
    Node *h = from_array(a, 7);
    int x;
    assert(pop_front(&h, &x) && x == 3);       /* 1 3 4 3 5 3 */
    assert(pop_back(&h, &x) && x == 3);        /* 1 3 4 3 5 */
    assert(delete_value(&h, 4));               /* 1 3 3 5 */
    assert(!delete_value(&h, 42));
    assert(delete_all(&h, 3) == 2);            /* 1 5 */
    int e[] = {1, 5};
    assert(equals_array(h, e, 2));
    assert(delete_at(&h, 1) && !delete_at(&h, 5));   /* 1 */
    print_list(h);
    assert(pop_front(&h, &x) && x == 1 && h == NULL && !pop_front(&h, &x));
    return 0;
}
