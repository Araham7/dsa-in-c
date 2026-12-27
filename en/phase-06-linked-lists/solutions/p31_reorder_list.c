/* Problem 31: Reorder L0 L1 ... Ln into L0 Ln L1 Ln-1 L2 Ln-2 ...  in place.
 *   [1,2,3,4,5] -> [1,5,2,4,3]
 * Three steps from this phase:
 *   1. split at the middle (first half keeps the extra node)
 *   2. reverse the second half
 *   3. interleave the two halves
 */
#include <assert.h>
#include "list_util.h"

void reorder(Node *head)
{
    if (!head || !head->next) return;
    Node *slow = head, *fast = head;
    while (fast->next && fast->next->next) { slow = slow->next; fast = fast->next->next; }
    Node *second = slow->next, *prev = NULL;
    slow->next = NULL;
    while (second) { Node *n = second->next; second->next = prev; prev = second; second = n; }
    for (Node *p = head, *q = prev; q; ) {               /* interleave */
        Node *pn = p->next, *qn = q->next;
        p->next = q;
        q->next = pn;
        p = pn;
        q = qn;
    }
}

int main(void)
{
    int a[50], w[50];
    for (int n = 0; n <= 50; n++) {
        for (int i = 0; i < n; i++) a[i] = i;
        for (int i = 0, l = 0, r = n - 1; i < n; i++) w[i] = (i % 2 == 0) ? a[l++] : a[r--];
        Node *h = from_array(a, n);
        reorder(h);
        assert(equals_array(h, w, n));
        free_list(&h);
    }
    printf("p31 OK\n");
    return 0;
}
