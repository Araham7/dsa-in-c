/* Problem 25: O(n) time aur O(1) extra space mein palindrome check, list ko
 *             theek waisa chhodte hue (baad mein node dar node verify kiya).
 * Saath hi tulna ke liye call stack (O(n) space) use karta recursive version:
 *   ek "front" pointer recursion ke peeche se khulte hue aage badhta hai.
 */
#include <assert.h>
#include "list_util.h"

static Node *rev(Node *h) { Node *p = NULL; while (h) { Node *n = h->next; h->next = p; p = h; h = n; } return p; }

int is_pal(Node *head)
{
    if (!head || !head->next) return 1;
    Node *slow = head, *fast = head;
    while (fast->next && fast->next->next) { slow = slow->next; fast = fast->next->next; }
    Node *second = rev(slow->next), *q = second;
    int ok = 1;
    for (Node *p = head; q; p = p->next, q = q->next) if (p->data != q->data) { ok = 0; break; }
    slow->next = rev(second);
    return ok;
}

static const Node *front;
static int check_rec(const Node *back)
{
    if (!back) return 1;
    if (!check_rec(back->next)) return 0;
    int same = front->data == back->data;
    front = front->next;
    return same;
}
int is_pal_rec(const Node *h) { front = h; return check_rec(h); }

int main(void)
{
    int r[40];
    Node *addr[40];
    for (int t = 0; t < 2000; t++) {
        int n = rnd(0, 40);
        for (int i = 0; i < n; i++) r[i] = rnd(0, 1);
        if (rnd(0, 1)) for (int i = 0; i < n / 2; i++) r[n - 1 - i] = r[i];     /* bahut saare palindromes banao */
        int want = 1;
        for (int i = 0; i < n / 2; i++) if (r[i] != r[n - 1 - i]) want = 0;
        Node *h = from_array(r, n);
        int k = 0;
        for (Node *c = h; c; c = c->next) addr[k++] = c;
        assert(is_pal(h) == want && is_pal_rec(h) == want);
        k = 0;
        for (Node *c = h; c; c = c->next) assert(c == addr[k++]);   /* wahi nodes, wahi kram */
        free_list(&h);
    }
    printf("p25 OK\n");
    return 0;
}
