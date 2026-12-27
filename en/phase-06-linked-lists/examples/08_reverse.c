/*
 * 08_reverse.c
 * ------------
 * Topic : Reversing a linked list - THE most asked linked-list question.
 *
 * Iterative, three pointers (O(n) time, O(1) space):
 *   prev = NULL, cur = head
 *   while cur:
 *       next = cur->next      save the rest of the list
 *       cur->next = prev      turn this arrow around
 *       prev = cur            step forward
 *       cur = next
 *   head = prev
 *
 *   NULL   1 -> 2 -> 3          NULL <- 1    2 -> 3        NULL <- 1 <- 2    3
 *   prev  cur                   prev  cur                         prev  cur
 *
 * Recursive: reverse the rest, then make the next node point back at me.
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
    if (!head || !head->next) return head;      /* 0 or 1 node: already reversed */
    Node *new_head = reverse_rec(head->next);   /* reverse everything after me */
    head->next->next = head;                    /* my old next now points back to me */
    head->next = NULL;                          /* I am the new last node */
    return new_head;
}

/* print in reverse WITHOUT changing the list (recursion does the work on the way back) */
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
