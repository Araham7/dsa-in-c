/* Problem 11: Reverse only the nodes from position m to n (1-based, m <= n),
 *             in ONE pass.   [1,2,3,4,5], m=2, n=4 -> [1,4,3,2,5]
 * Walk 'before' to node m-1 (a dummy handles m = 1). Then repeatedly take the
 * node AFTER the current first-of-segment and move it to the front of the segment
 * ("head insertion"): n - m moves.
 */
#include <assert.h>
#include "list_util.h"

Node *reverse_between(Node *head, int m, int n)
{
    Node dummy = {0, head}, *before = &dummy;
    for (int i = 1; i < m; i++) before = before->next;
    Node *first = before->next;                  /* will end up as the segment's last node */
    for (int i = 0; i < n - m; i++) {
        Node *move = first->next;
        first->next = move->next;                /* unlink 'move' */
        move->next = before->next;               /* put it at the front of the segment */
        before->next = move;
    }
    return dummy.next;
}

int main(void)
{
    int a[] = {1, 2, 3, 4, 5}, e[] = {1, 4, 3, 2, 5};
    Node *h = reverse_between(from_array(a, 5), 2, 4);
    assert(equals_array(h, e, 5));
    free_list(&h);
    int b[30], w[30];
    for (int len = 1; len <= 30; len++)
        for (int m = 1; m <= len; m++)
            for (int n = m; n <= len; n++) {
                for (int i = 0; i < len; i++) b[i] = w[i] = i;
                for (int i = 0; i <= (n - m) / 2; i++) { int t = w[m - 1 + i]; w[m - 1 + i] = w[n - 1 - i]; w[n - 1 - i] = t; }
                h = reverse_between(from_array(b, len), m, n);
                assert(equals_array(h, w, len));
                free_list(&h);
            }
    printf("p11 OK\n");
    return 0;
}
