/* Problem 03: Insert value v so it becomes the node at 1-based position pos
 *             (1 = new head, len+1 = new tail). Return 0 for invalid positions.
 * Uses Node ** so inserting at position 1 changes the caller's head.
 * Checked against the same operation on an array.
 */
#include <assert.h>
#include <string.h>
#include "list_util.h"

int insert_pos(Node **head, int pos, int v)
{
    if (pos < 1) return 0;
    Node **link = head;
    for (int i = 1; i < pos; i++) {          /* move link to the pointer that will point at the new node */
        if (!*link) return 0;                /* position beyond len + 1 */
        link = &(*link)->next;
    }
    Node *n = new_node(v);
    n->next = *link;
    *link = n;
    return 1;
}

int main(void)
{
    int ref[200], n = 0, out[200];
    Node *h = NULL;
    for (int t = 0; t < 2000 && n < 200; t++) {           /* stop before the reference array is full */
        int pos = rnd(0, n + 2), v = rnd(0, 99);
        int ok = insert_pos(&h, pos, v);
        int valid = pos >= 1 && pos <= n + 1;
        assert(ok == valid);
        if (valid) { memmove(ref + pos, ref + pos - 1, (n - pos + 1) * sizeof(int)); ref[pos - 1] = v; n++; }
        assert(to_array(h, out) == n && memcmp(out, ref, n * sizeof(int)) == 0);
    }
    assert(n == 200);
    free_list(&h);
    printf("p03 OK\n");
    return 0;
}
