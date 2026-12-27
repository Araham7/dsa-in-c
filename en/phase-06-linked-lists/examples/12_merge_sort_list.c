/*
 * 12_merge_sort_list.c
 * --------------------
 * Topic : Sorting a linked list with MERGE SORT - the natural choice for lists:
 *   - no random access needed (quick sort and heap sort need it)
 *   - merging relinks nodes, so no O(n) buffer is needed
 *   - stable
 *
 *   sort(list):
 *     if 0 or 1 node: done
 *     split in half with slow/fast pointers (FIRST middle), cut the link
 *     sort both halves, merge them
 * O(n log n) time, O(log n) recursion stack.
 */

#include <assert.h>
#include "list_util.h"

static Node *merge(Node *a, Node *b)
{
    Node d = {0, NULL}, *t = &d;
    while (a && b) {
        if (a->data <= b->data) { t->next = a; a = a->next; } else { t->next = b; b = b->next; }
        t = t->next;
    }
    t->next = a ? a : b;
    return d.next;
}

Node *merge_sort(Node *head)
{
    if (!head || !head->next) return head;
    Node *slow = head, *fast = head->next;        /* fast starts one ahead -> slow = first middle */
    while (fast && fast->next) { slow = slow->next; fast = fast->next->next; }
    Node *right = slow->next;
    slow->next = NULL;                            /* cut into two lists */
    return merge(merge_sort(head), merge_sort(right));
}

static int cmp(const void *x, const void *y) { int a = *(const int *)x, b = *(const int *)y; return (a > b) - (a < b); }

int main(void)
{
    int a[2000], s[2000];
    for (int t = 0; t < 200; t++) {
        int n = rnd(0, 2000);
        for (int i = 0; i < n; i++) s[i] = a[i] = rnd(-100, 100);
        qsort(s, n, sizeof(int), cmp);
        Node *h = merge_sort(from_array(a, n));
        assert(equals_array(h, s, n));
        free_list(&h);
    }
    int d[] = {4, 2, 1, 3};
    Node *h = merge_sort(from_array(d, 4));
    print_list(h);
    free_list(&h);
    return 0;
}
