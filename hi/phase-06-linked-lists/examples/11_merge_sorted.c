/*
 * 11_merge_sorted.c
 * -----------------
 * विषय : दो SORTED lists को nodes को दोबारा जोड़कर एक sorted list में merge करें
 *         (नए nodes नहीं, कॉपी नहीं)। O(n + m) समय, O(1) अतिरिक्त स्थान।
 *
 *   dummy -> (हर बार छोटा head चुनें) ... -> बचा हुआ
 *
 * Dummy node + tail पॉइंटर पहले node के विशेष मामले से बचाता है।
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
    tail->next = a ? a : b;          /* जो बचा है उसे जोड़ें (पहले से sorted) */
    return dummy.next;
}

Node *merge_rec(Node *a, Node *b)    /* recursive संस्करण: सुंदर पर O(n) stack */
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
