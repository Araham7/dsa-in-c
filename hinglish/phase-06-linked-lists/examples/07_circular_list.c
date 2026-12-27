/*
 * 07_circular_list.c
 * ------------------
 * Topic : Circular linked list - aakhri node wapas PEHLE ki taraf point karta hai.
 *
 *        +--------------------------------+
 *        v                                |
 *      [1] --> [2] --> [3] --> [4] -------+
 *                               ^
 *                              tail   (tail->next head hai!)
 *
 * Sirf TAIL pointer rakhne se dono siron ka O(1) access milta hai:
 *   head = tail->next
 *   aage insert: new->next = tail->next; tail->next = new
 *   peeche insert : wahi, phir tail = new
 * Traversal ko shuruaat par wapas aane par rukna chahiye (koi NULL nahi hai).
 * Upyog: round-robin scheduling, multiplayer baari, Josephus problem.
 */

#include <assert.h>
#include "list_util.h"

void cpush_front(Node **tail, int v)
{
    Node *n = new_node(v);
    if (!*tail) { n->next = n; *tail = n; return; }     /* akela node khud ki taraf point karta hai */
    n->next = (*tail)->next;
    (*tail)->next = n;
}

void cpush_back(Node **tail, int v)
{
    cpush_front(tail, v);
    *tail = (*tail)->next;                              /* naya aage wala tail ban jaata hai */
}

int clength(const Node *tail)
{
    if (!tail) return 0;
    int n = 0;
    const Node *c = tail->next;
    do { n++; c = c->next; } while (c != tail->next);   /* head par wapas aane par ruko */
    return n;
}

void cprint(const Node *tail)
{
    if (!tail) { printf("(empty)\n"); return; }
    const Node *c = tail->next;
    do { printf("%d ", c->data); c = c->next; } while (c != tail->next);
    printf("(back to %d)\n", tail->next->data);
}

/* NOTE: naam cfree() nahi - glibc mein us naam ka ek purana library function pehle se hai,
   aur use dobara use karna valgrind jaise tools ko confuse karta hai. Library naamon se bacho! */
void circular_free(Node **tail)
{
    if (!*tail) return;
    Node *head = (*tail)->next;
    (*tail)->next = NULL;                               /* ghera todo, phir saadhaaran free karo */
    free_list(&head);
    *tail = NULL;
}

/* Josephus: ghere mein n log, har k-th hataya jaata hai; aakhri kaun? (1-based) */
int josephus(int n, int k)
{
    Node *tail = NULL;
    for (int i = 1; i <= n; i++) cpush_back(&tail, i);
    Node *prev = tail;                                  /* current insaan se pehle ka node */
    while (prev->next != prev) {                        /* ek se zyada bache */
        for (int s = 1; s < k; s++) prev = prev->next;  /* k-1 steps chalo */
        Node *out = prev->next;
        prev->next = out->next;                         /* k-th hatao */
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
