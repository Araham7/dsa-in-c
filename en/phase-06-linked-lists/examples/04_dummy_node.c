/*
 * 04_dummy_node.c
 * ---------------
 * Topic : The DUMMY (sentinel) head node - the most useful linked-list trick.
 *
 * Many operations need a special case when the HEAD changes. A dummy node placed
 * BEFORE the real head means every real node has a predecessor, so one piece of
 * code handles every position. At the end, the real list is dummy.next.
 *
 *   dummy --> [1] --> [2] --> [6] --> [3] --> NULL
 *   (dummy lives on the stack; we never free it)
 *
 * Example: remove every node whose value is 'v'. Compare the two versions.
 */

#include <assert.h>
#include "list_util.h"

/* without a dummy: the head needs its own loop */
Node *remove_no_dummy(Node *head, int v)
{
    while (head && head->data == v) {          /* special case: matches at the front */
        Node *t = head; head = head->next; free(t);
    }
    for (Node *cur = head; cur && cur->next; ) {
        if (cur->next->data == v) { Node *t = cur->next; cur->next = t->next; free(t); }
        else cur = cur->next;
    }
    return head;
}

/* with a dummy: one uniform loop */
Node *remove_with_dummy(Node *head, int v)
{
    Node dummy = {0, head};                    /* stack node in front of the list */
    Node *prev = &dummy;
    while (prev->next) {
        if (prev->next->data == v) { Node *t = prev->next; prev->next = t->next; free(t); }
        else prev = prev->next;
    }
    return dummy.next;                         /* the (possibly new) head */
}

int main(void)
{
    int a[] = {6, 6, 1, 2, 6, 3, 6};
    Node *x = from_array(a, 7), *y = from_array(a, 7);
    x = remove_no_dummy(x, 6);
    y = remove_with_dummy(y, 6);
    int e[] = {1, 2, 3};
    assert(equals_array(x, e, 3) && equals_array(y, e, 3));
    print_list(y);
    free_list(&x); free_list(&y);

    int all6[] = {6, 6, 6};
    y = remove_with_dummy(from_array(all6, 3), 6);
    assert(y == NULL);                         /* everything removed: still correct */
    return 0;
}
