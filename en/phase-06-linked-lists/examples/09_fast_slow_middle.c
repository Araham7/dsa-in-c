/*
 * 09_fast_slow_middle.c
 * ---------------------
 * Topic : Fast and slow pointers ("tortoise and hare").
 *
 * MIDDLE: slow moves 1 step, fast moves 2. When fast reaches the end, slow is
 * in the middle - one pass, no length needed.
 *   1 2 3 4 5   -> 3            1 2 3 4 5 6  -> 4 (second middle)
 *
 * N-TH FROM THE END: move 'lead' n steps ahead first; then move both together.
 * When lead falls off the end, 'trail' is n nodes from the end.
 *   [1 2 3 4 5], n = 2 -> 4
 */

#include <assert.h>
#include "list_util.h"

Node *middle(Node *head)                    /* second middle for even length */
{
    Node *slow = head, *fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

Node *middle_first(Node *head)              /* first middle for even length (useful for splitting) */
{
    if (!head) return NULL;
    Node *slow = head, *fast = head->next;
    while (fast && fast->next) { slow = slow->next; fast = fast->next->next; }
    return slow;
}

Node *nth_from_end(Node *head, int n)       /* n = 1 is the last node */
{
    Node *lead = head, *trail = head;
    for (int i = 0; i < n; i++) {
        if (!lead) return NULL;             /* list shorter than n */
        lead = lead->next;
    }
    while (lead) { lead = lead->next; trail = trail->next; }
    return trail;
}

int main(void)
{
    for (int n = 1; n <= 12; n++) {
        int a[12];
        for (int i = 0; i < n; i++) a[i] = i + 1;
        Node *h = from_array(a, n);
        assert(middle(h)->data == n / 2 + 1);           /* second middle */
        assert(middle_first(h)->data == (n + 1) / 2);   /* first middle */
        for (int k = 1; k <= n; k++) assert(nth_from_end(h, k)->data == n - k + 1);
        assert(nth_from_end(h, n + 1) == NULL);
        free_list(&h);
    }
    int b[] = {1, 2, 3, 4, 5, 6};
    Node *h = from_array(b, 6);
    printf("middle of 1..6: %d (second), %d (first)\n", middle(h)->data, middle_first(h)->data);
    free_list(&h);
    return 0;
}
