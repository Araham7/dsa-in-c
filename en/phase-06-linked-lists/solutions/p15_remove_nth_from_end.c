/* Problem 15: Remove the n-th node from the END in one pass.
 *   [1,2,3,4,5], n = 2 -> [1,2,3,5]
 * Dummy + two pointers: move 'lead' n+1 steps from the dummy, then move both
 * until lead is NULL; 'trail' is then just BEFORE the node to delete.
 */
#include <assert.h>
#include "list_util.h"

Node *remove_nth_from_end(Node *head, int n)
{
    Node dummy = {0, head}, *lead = &dummy, *trail = &dummy;
    for (int i = 0; i <= n; i++) { if (!lead) return head; lead = lead->next; }   /* n > length: unchanged */
    while (lead) { lead = lead->next; trail = trail->next; }
    Node *victim = trail->next;
    trail->next = victim->next;
    free(victim);
    return dummy.next;
}

int main(void)
{
    int a[30], w[30];
    for (int len = 1; len <= 30; len++)
        for (int n = 1; n <= len; n++) {
            for (int i = 0; i < len; i++) a[i] = i;
            int k = 0;
            for (int i = 0; i < len; i++) if (i != len - n) w[k++] = a[i];
            Node *h = remove_nth_from_end(from_array(a, len), n);
            assert(equals_array(h, w, k));
            free_list(&h);
        }
    printf("p15 OK\n");
    return 0;
}
