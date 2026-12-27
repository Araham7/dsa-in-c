/* Problem 33: Flatten a multilevel DOUBLY linked list. Some nodes have a 'child'
 *             pointer to another doubly linked list (which may have children too).
 *             Produce one level: each child list is spliced in right after its parent.
 *   1-2-3-4            ->   1 2 7 8 11 12 9 3 4
 *     |
 *     7-8-9
 *       |
 *       11-12
 * Iterative: when a node has a child, find the child list's tail, splice the
 * whole child list between the node and its next, clear 'child'. Continue.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

typedef struct mnode { int val; struct mnode *prev, *next, *child; } MNode;
static MNode *mk(int v) { MNode *n = calloc(1, sizeof *n); if (!n) exit(1); n->val = v; return n; }

static MNode *chain(const int *v, int n)
{
    MNode *h = NULL, *t = NULL;
    for (int i = 0; i < n; i++) { MNode *x = mk(v[i]); x->prev = t; if (t) t->next = x; else h = x; t = x; }
    return h;
}
static MNode *nth(MNode *h, int k) { while (k--) h = h->next; return h; }

MNode *flatten(MNode *head)
{
    for (MNode *cur = head; cur; cur = cur->next) {
        if (!cur->child) continue;
        MNode *child = cur->child, *tail = child;
        while (tail->next) tail = tail->next;
        tail->next = cur->next;                      /* child tail -> old next */
        if (cur->next) cur->next->prev = tail;
        cur->next = child;                           /* cur -> child head */
        child->prev = cur;
        cur->child = NULL;
    }
    return head;
}

int main(void)
{
    int a[] = {1, 2, 3, 4}, b[] = {7, 8, 9}, c[] = {11, 12};
    MNode *A = chain(a, 4), *B = chain(b, 3), *C = chain(c, 2);
    nth(A, 1)->child = B;            /* 2 -> 7 */
    nth(B, 1)->child = C;            /* 8 -> 11 */
    MNode *h = flatten(A);
    int want[] = {1, 2, 7, 8, 11, 12, 9, 3, 4}, i = 0;
    MNode *prev = NULL;
    for (MNode *x = h; x; prev = x, x = x->next, i++) {
        assert(x->val == want[i] && x->prev == prev && x->child == NULL);
    }
    assert(i == 9);
    while (h) { MNode *n = h->next; free(h); h = n; }
    printf("p33 OK\n");
    return 0;
}
