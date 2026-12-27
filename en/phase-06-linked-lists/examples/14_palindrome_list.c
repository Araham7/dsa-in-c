/*
 * 14_palindrome_list.c
 * --------------------
 * Topic : Is the list a palindrome?  1 2 3 2 1 -> yes.  O(n) time, O(1) space.
 *
 * Combine three techniques from this phase:
 *   1. find the middle (fast/slow)
 *   2. reverse the second half
 *   3. compare the first half with the reversed second half
 *   4. reverse the second half BACK (leave the caller's list unchanged)
 */

#include <assert.h>
#include "list_util.h"

static Node *reverse(Node *h)
{
    Node *prev = NULL;
    while (h) { Node *n = h->next; h->next = prev; prev = h; h = n; }
    return prev;
}

int is_palindrome(Node *head)
{
    if (!head || !head->next) return 1;
    Node *slow = head, *fast = head;
    while (fast->next && fast->next->next) { slow = slow->next; fast = fast->next->next; }
    Node *second = reverse(slow->next);          /* slow = end of the first half */
    int ok = 1;
    for (Node *p = head, *q = second; q; p = p->next, q = q->next)
        if (p->data != q->data) { ok = 0; break; }
    slow->next = reverse(second);                /* restore */
    return ok;
}

int main(void)
{
    int a[] = {1, 2, 3, 2, 1}, b[] = {1, 2, 2, 1}, c[] = {1, 2, 3};
    Node *x = from_array(a, 5), *y = from_array(b, 4), *z = from_array(c, 3);
    assert(is_palindrome(x) && is_palindrome(y) && !is_palindrome(z));
    assert(equals_array(x, a, 5) && equals_array(z, c, 3));   /* lists restored */
    free_list(&x); free_list(&y); free_list(&z);

    int r[30];
    for (int t = 0; t < 2000; t++) {
        int n = rnd(0, 30);
        for (int i = 0; i < n; i++) r[i] = rnd(0, 1);
        int want = 1;
        for (int i = 0; i < n / 2; i++) if (r[i] != r[n - 1 - i]) want = 0;
        Node *h = from_array(r, n);
        assert(is_palindrome(h) == want && equals_array(h, r, n));
        free_list(&h);
    }
    printf("palindrome checks passed\n");
    return 0;
}
