/* সমস্যা 09: তিনটি পয়েন্টারে list iteratively উল্টাও; random list-এ যাচাই করো
 *             দুবার উল্টালে মূল ফেরে আর প্রতিটি
 *             node আবার ব্যবহৃত হয় (কোনো allocation নয়)।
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
        if (n) assert(first->next == NULL);          /* পুরোনো head এখন tail */
        h = reverse(h);
        assert(equals_array(h, a, n) && h == first); /* একই node, মূল ক্রম */
        free_list(&h);
    }
    printf("p09 OK\n");
    return 0;
}
