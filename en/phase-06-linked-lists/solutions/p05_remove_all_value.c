/* Problem 05: Remove every node with value v; return the new head (dummy-node
 *             style). Also count how many were removed.
 *   [1,2,6,3,4,5,6], v = 6 -> [1,2,3,4,5]
 */
#include <assert.h>
#include "list_util.h"

Node *remove_all(Node *head, int v, int *removed)
{
    Node dummy = {0, head}, *prev = &dummy;
    *removed = 0;
    while (prev->next) {
        if (prev->next->data == v) {
            Node *t = prev->next;
            prev->next = t->next;
            free(t);
            (*removed)++;
        } else prev = prev->next;
    }
    return dummy.next;
}

int main(void)
{
    int a[60], keep[60], r;
    for (int t = 0; t < 500; t++) {
        int n = rnd(0, 60), v = rnd(0, 3), k = 0, cnt = 0;
        for (int i = 0; i < n; i++) { a[i] = rnd(0, 3); if (a[i] == v) cnt++; else keep[k++] = a[i]; }
        Node *h = remove_all(from_array(a, n), v, &r);
        assert(r == cnt && equals_array(h, keep, k));
        free_list(&h);
    }
    printf("p05 OK\n");
    return 0;
}
