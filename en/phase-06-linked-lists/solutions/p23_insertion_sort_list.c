/* Problem 23: Insertion sort on a linked list: take nodes one by one from the
 *             input and splice each into its place in a growing sorted list
 *             (headed by a dummy). O(n^2), O(1) extra, stable.
 */
#include <assert.h>
#include <stdlib.h>
#include "list_util.h"

Node *insertion_sort(Node *head)
{
    Node sorted = {0, NULL};
    while (head) {
        Node *cur = head;
        head = head->next;
        Node *p = &sorted;
        while (p->next && p->next->data <= cur->data) p = p->next;   /* <= keeps it stable */
        cur->next = p->next;
        p->next = cur;
    }
    return sorted.next;
}

static int cmp(const void *x, const void *y) { return *(const int *)x - *(const int *)y; }

int main(void)
{
    int a[300];
    for (int t = 0; t < 300; t++) {
        int n = rnd(0, 300);
        for (int i = 0; i < n; i++) a[i] = rnd(0, 40);
        Node *h = insertion_sort(from_array(a, n));
        qsort(a, n, sizeof(int), cmp);
        assert(equals_array(h, a, n));
        free_list(&h);
    }
    printf("p23 OK\n");
    return 0;
}
