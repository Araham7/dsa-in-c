/* Problem 30: ODD positions (1st, 3rd, ...) ke nodes pehle group karo, phir EVEN
 *             positions, har group ke andar kram rakhte hue. O(n), O(1).
 *   [1,2,3,4,5] -> [1,3,5,2,4]
 */
#include <assert.h>
#include "list_util.h"

Node *odd_even(Node *head)
{
    if (!head) return NULL;
    Node *odd = head, *even = head->next, *even_head = even;
    while (even && even->next) {
        odd->next = even->next;  odd = odd->next;      /* agla odd */
        even->next = odd->next;  even = even->next;    /* agla even */
    }
    odd->next = even_head;                             /* evens jodo */
    return head;
}

int main(void)
{
    int a[40], w[40];
    for (int n = 0; n <= 40; n++) {
        int k = 0;
        for (int i = 0; i < n; i++) a[i] = i + 1;
        for (int i = 0; i < n; i += 2) w[k++] = a[i];
        for (int i = 1; i < n; i += 2) w[k++] = a[i];
        Node *h = odd_even(from_array(a, n));
        assert(equals_array(h, w, n));
        free_list(&h);
    }
    printf("p30 OK\n");
    return 0;
}
