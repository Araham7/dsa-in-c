/*
 * 13_reverse_k_group.c
 * --------------------
 * Topic : Nodes ko k ke groups mein ulto; k se chhota bacha group
 *         waisa hi rehta hai.
 *   1 2 3 4 5, k = 2 -> 2 1 4 3 5         k = 3 -> 3 2 1 4 5
 *
 * Har group ke liye: check karo k nodes maujood hain, unhe in place ulto, phir silo:
 *   (pichhle group ka tail) -> (naye group ka head) ... (naye group ka tail) -> (baaki)
 * Dummy node pehle group ko bhi ek "pichhla tail" deta hai.
 */

#include <assert.h>
#include "list_util.h"

Node *reverse_k(Node *head, int k)
{
    Node dummy = {0, head}, *group_prev = &dummy;
    for (;;) {
        Node *kth = group_prev;
        for (int i = 0; i < k && kth; i++) kth = kth->next;     /* is group ka k-th node */
        if (!kth) break;                                         /* k se kam bache */
        Node *group_next = kth->next;
        Node *prev = group_next, *cur = group_prev->next;        /* ulto: naya tail group_next se judta hai */
        while (cur != group_next) {
            Node *nx = cur->next;
            cur->next = prev;
            prev = cur;
            cur = nx;
        }
        Node *old_first = group_prev->next;                      /* group ka tail ban jaata hai */
        group_prev->next = kth;                                  /* kth naya group head hai */
        group_prev = old_first;
    }
    return dummy.next;
}

int main(void)
{
    int a[] = {1, 2, 3, 4, 5};
    Node *h = reverse_k(from_array(a, 5), 2);
    int e2[] = {2, 1, 4, 3, 5};
    assert(equals_array(h, e2, 5));
    free_list(&h);
    h = reverse_k(from_array(a, 5), 3);
    int e3[] = {3, 2, 1, 4, 5};
    assert(equals_array(h, e3, 5));
    print_list(h);
    free_list(&h);

    int b[40], want[40];
    for (int n = 0; n <= 40; n++)
        for (int k = 1; k <= 6; k++) {
            for (int i = 0; i < n; i++) b[i] = i;
            for (int g = 0; g + k <= n; g += k)                  /* array se apekshit result */
                for (int i = 0; i < k; i++) want[g + i] = b[g + k - 1 - i];
            for (int i = n - n % k; i < n; i++) want[i] = b[i];
            h = reverse_k(from_array(b, n), k);
            assert(equals_array(h, want, n));
            free_list(&h);
        }
    return 0;
}
