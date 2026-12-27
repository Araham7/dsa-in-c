/*
 * 08_reverse.c
 * ------------
 * Topic : Linked list ulatna - SABSE zyada poocha jaane wala linked-list sawaal.
 *
 * Iterative, teen pointers (O(n) time, O(1) space):
 *   prev = NULL, cur = head
 *   while cur:
 *       next = cur->next      baaki list save karo
 *       cur->next = prev      ye teer palto
 *       prev = cur            aage badho
 *       cur = next
 *   head = prev
 *
 *   NULL   1 -> 2 -> 3          NULL <- 1    2 -> 3        NULL <- 1 <- 2    3
 *   prev  cur                   prev  cur                         prev  cur
 *
 * Recursive: baaki ulto, phir agle node ko wapas meri taraf point karwao.
 */

#include <assert.h>
#include "list_util.h"

Node *reverse_iter(Node *head)
{
    Node *prev = NULL, *cur = head;
    while (cur) {
        Node *next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }
    return prev;
}

Node *reverse_rec(Node *head)
{
    if (!head || !head->next) return head;      /* 0 ya 1 node: pehle se ulta */
    Node *new_head = reverse_rec(head->next);   /* mere baad sab ulto */
    head->next->next = head;                    /* mera purana next ab wapas meri taraf point karta hai */
    head->next = NULL;                          /* main naya aakhri node hoon */
    return new_head;
}

/* list badle BINA ulta print (recursion wapas aate hue kaam karta hai) */
void print_reverse(const Node *h)
{
    if (!h) return;
    print_reverse(h->next);
    printf("%d ", h->data);
}

int main(void)
{
    int a[] = {1, 2, 3, 4, 5};
    Node *h = from_array(a, 5);
    printf("printed backwards: "); print_reverse(h); printf("\n");
    h = reverse_iter(h);
    print_list(h);
    int r[] = {5, 4, 3, 2, 1};
    assert(equals_array(h, r, 5));
    h = reverse_rec(h);
    assert(equals_array(h, a, 5));
    free_list(&h);

    assert(reverse_iter(NULL) == NULL);
    Node *one = new_node(7);
    assert(reverse_rec(one) == one && one->next == NULL);
    free(one);
    return 0;
}
