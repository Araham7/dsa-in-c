/*
 * 07_circular_list.c
 * ------------------
 * Topic : Circular linked list - the last node points back to the FIRST.
 *
 *        +--------------------------------+
 *        v                                |
 *      [1] --> [2] --> [3] --> [4] -------+
 *                               ^
 *                              tail   (tail->next is the head!)
 *
 * Keeping only a TAIL pointer gives O(1) access to both ends:
 *   head = tail->next
 *   insert at front: new->next = tail->next; tail->next = new
 *   insert at back : same, then tail = new
 * Traversal must stop when we come back to the start (there is no NULL).
 * Uses: round-robin scheduling, multiplayer turns, the Josephus problem.
 */

#include <assert.h>
#include "list_util.h"

void cpush_front(Node **tail, int v)
{
    Node *n = new_node(v);
    if (!*tail) { n->next = n; *tail = n; return; }     /* single node points to itself */
    n->next = (*tail)->next;
    (*tail)->next = n;
}

void cpush_back(Node **tail, int v)
{
    cpush_front(tail, v);
    *tail = (*tail)->next;                              /* the new front becomes the tail */
}

int clength(const Node *tail)
{
    if (!tail) return 0;
    int n = 0;
    const Node *c = tail->next;
    do { n++; c = c->next; } while (c != tail->next);   /* stop when back at the head */
    return n;
}

void cprint(const Node *tail)
{
    if (!tail) { printf("(empty)\n"); return; }
    const Node *c = tail->next;
    do { printf("%d ", c->data); c = c->next; } while (c != tail->next);
    printf("(back to %d)\n", tail->next->data);
}

/* NOTE: not named cfree() - glibc already has an old library function with that
   name, and reusing it confuses tools like valgrind. Avoid library names! */
void circular_free(Node **tail)
{
    if (!*tail) return;
    Node *head = (*tail)->next;
    (*tail)->next = NULL;                               /* break the circle, then free normally */
    free_list(&head);
    *tail = NULL;
}

/* Josephus: n people in a circle, every k-th is removed; who is last? (1-based) */
int josephus(int n, int k)
{
    Node *tail = NULL;
    for (int i = 1; i <= n; i++) cpush_back(&tail, i);
    Node *prev = tail;                                  /* node before the current person */
    while (prev->next != prev) {                        /* more than one left */
        for (int s = 1; s < k; s++) prev = prev->next;  /* move k-1 steps */
        Node *out = prev->next;
        prev->next = out->next;                         /* remove the k-th */
        free(out);
    }
    int survivor = prev->data;
    free(prev);
    return survivor;
}

int main(void)
{
    Node *tail = NULL;
    for (int i = 1; i <= 4; i++) cpush_back(&tail, i);
    cpush_front(&tail, 0);
    cprint(tail);
    assert(clength(tail) == 5 && tail->data == 4 && tail->next->data == 0);
    circular_free(&tail);

    assert(josephus(7, 3) == 4 && josephus(1, 5) == 1);
    printf("Josephus(41, 3): survivor %d\n", josephus(41, 3));
    return 0;
}
