/* Problem 15: Ek pass mein AAKHIR se n-th node hatao.
 *   [1,2,3,4,5], n = 2 -> [1,2,3,5]
 * Dummy + do pointers: 'lead' ko dummy se n+1 steps chalao, phir dono ko
 * tab tak chalao jab tak lead NULL na ho; 'trail' tab delete hone wale node se theek PEHLE hai.
 */
#include <assert.h>
#include "list_util.h"

Node *remove_nth_from_end(Node *head, int n)
{
    Node dummy = {0, head}, *lead = &dummy, *trail = &dummy;
    for (int i = 0; i <= n; i++) { if (!lead) return head; lead = lead->next; }   /* n > length: badla nahi */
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
