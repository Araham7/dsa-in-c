/* Problem 09: Teen pointers se list iteratively ulto; random lists par verify karo
 *             ki do baar ulatne se original wapas aata hai aur har
 *             node dobara use hota hai (koi allocation nahi).
 */
#include <assert.h>
#include "list_util.h"

Node *reverse(Node *head)
{
    Node *prev = NULL;
    while (head) {
        Node *next = head->next;
        head->next = prev;
        prev = head;
        head = next;
    }
    return prev;
}

int main(void)
{
    int a[100], r[100];
    for (int t = 0; t < 300; t++) {
        int n = rnd(0, 100);
        for (int i = 0; i < n; i++) { a[i] = rnd(-50, 50); }
        for (int i = 0; i < n; i++) r[i] = a[n - 1 - i];
        Node *h = from_array(a, n), *first = h;
        h = reverse(h);
        assert(equals_array(h, r, n));
        if (n) assert(first->next == NULL);          /* purana head ab tail hai */
        h = reverse(h);
        assert(equals_array(h, a, n) && h == first); /* wahi nodes, asli kram */
        free_list(&h);
    }
    printf("p09 OK\n");
    return 0;
}
