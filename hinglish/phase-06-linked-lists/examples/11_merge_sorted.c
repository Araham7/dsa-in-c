/*
 * 11_merge_sorted.c
 * -----------------
 * Topic : Do SORTED lists ko nodes ko DOBARA JODKAR ek sorted list mein merge karo
 *         (naye nodes nahi, copy nahi). O(n + m) time, O(1) extra space.
 *
 *   dummy -> (har baar chhota head chuno) ... -> bacha hua
 *
 * Dummy node + tail pointer pehle node ke special case se bachata hai.
 */

#include <assert.h>
#include "list_util.h"

Node *merge(Node *a, Node *b)
{
    Node dummy = {0, NULL}, *tail = &dummy;
    while (a && b) {
        if (a->data <= b->data) { tail->next = a; a = a->next; }   /* <= : stable */
        else                    { tail->next = b; b = b->next; }
        tail = tail->next;
    }
    tail->next = a ? a : b;          /* jo bacha hai use jodo (pehle se sorted) */
    return dummy.next;
}

Node *merge_rec(Node *a, Node *b)    /* recursive version: sundar par O(n) stack */
{
    if (!a) return b;
    if (!b) return a;
    if (a->data <= b->data) { a->next = merge_rec(a->next, b); return a; }
    b->next = merge_rec(a, b->next);
    return b;
}

int main(void)
{
    int x[] = {1, 4, 7, 10}, y[] = {2, 3, 8};
    Node *m = merge(from_array(x, 4), from_array(y, 3));
    print_list(m);
    int e[] = {1, 2, 3, 4, 7, 8, 10};
    assert(equals_array(m, e, 7));
    free_list(&m);

    m = merge_rec(from_array(y, 3), from_array(x, 4));
    assert(equals_array(m, e, 7));
    free_list(&m);
    assert(merge(NULL, NULL) == NULL);
    return 0;
}
