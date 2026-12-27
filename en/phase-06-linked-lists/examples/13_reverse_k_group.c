/*
 * 13_reverse_k_group.c
 * --------------------
 * Topic : Reverse the nodes in groups of k; a leftover group shorter than k
 *         stays as it is.
 *   1 2 3 4 5, k = 2 -> 2 1 4 3 5         k = 3 -> 3 2 1 4 5
 *
 * For each group: check that k nodes exist, reverse them in place, then stitch:
 *   (previous group's tail) -> (new group head) ... (new group tail) -> (rest)
 * A dummy node gives the first group a "previous tail" too.
 */

#include <assert.h>
#include "list_util.h"

Node *reverse_k(Node *head, int k)
{
    Node dummy = {0, head}, *group_prev = &dummy;
    for (;;) {
        Node *kth = group_prev;
        for (int i = 0; i < k && kth; i++) kth = kth->next;     /* k-th node of this group */
        if (!kth) break;                                         /* fewer than k left */
        Node *group_next = kth->next;
        Node *prev = group_next, *cur = group_prev->next;        /* reverse: new tail links to group_next */
        while (cur != group_next) {
            Node *nx = cur->next;
            cur->next = prev;
            prev = cur;
            cur = nx;
        }
        Node *old_first = group_prev->next;                      /* becomes the group's tail */
        group_prev->next = kth;                                  /* kth is the new group head */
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
            for (int g = 0; g + k <= n; g += k)                  /* expected result with an array */
                for (int i = 0; i < k; i++) want[g + i] = b[g + k - 1 - i];
            for (int i = n - n % k; i < n; i++) want[i] = b[i];
            h = reverse_k(from_array(b, n), k);
            assert(equals_array(h, want, n));
            free_list(&h);
        }
    return 0;
}
