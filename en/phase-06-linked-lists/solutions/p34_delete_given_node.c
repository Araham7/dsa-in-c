/* Problem 34: Delete a node when you are given ONLY a pointer to that node (not
 *             the head), and it is not the last node.
 *   [4,5,1,9], delete the node 5 -> [4,1,9]
 * We can't reach the predecessor. Trick: copy the NEXT node's value into this
 * node, then delete the next node instead.
 * (Note: this changes node identities - another pointer to the 'next' node
 * would now dangle. That's why it only works for the last-node-excluded case
 * and is considered a trick, not a general technique.)
 */
#include <assert.h>
#include "list_util.h"

void delete_node(Node *node)
{
    Node *nx = node->next;          /* must exist */
    node->data = nx->data;
    node->next = nx->next;
    free(nx);
}

int main(void)
{
    int a[] = {4, 5, 1, 9}, e[] = {4, 1, 9};
    Node *h = from_array(a, 4);
    delete_node(h->next);
    assert(equals_array(h, e, 3));
    free_list(&h);
    int b[30], w[30];
    for (int n = 2; n <= 30; n++)
        for (int k = 0; k < n - 1; k++) {
            for (int i = 0; i < n; i++) b[i] = i * 7;
            int m = 0;
            for (int i = 0; i < n; i++) if (i != k) w[m++] = b[i];
            h = from_array(b, n);
            Node *target = h;
            for (int i = 0; i < k; i++) target = target->next;
            delete_node(target);
            assert(equals_array(h, w, m));
            free_list(&h);
        }
    printf("p34 OK\n");
    return 0;
}
