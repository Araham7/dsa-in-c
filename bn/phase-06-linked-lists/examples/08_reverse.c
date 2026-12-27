/*
 * 08_reverse.c
 * ------------
 * বিষয় : Linked list উল্টানো - সবচেয়ে বেশি জিজ্ঞাসিত linked-list প্রশ্ন।
 *
 * Iterative, তিনটি পয়েন্টার (O(n) সময়, O(1) জায়গা):
 *   prev = NULL, cur = head
 *   while cur:
 *       next = cur->next      বাকি list রেখে দাও
 *       cur->next = prev      এই তীর উল্টাও
 *       prev = cur            এগোও
 *       cur = next
 *   head = prev
 *
 *   NULL   1 -> 2 -> 3          NULL <- 1    2 -> 3        NULL <- 1 <- 2    3
 *   prev  cur                   prev  cur                         prev  cur
 *
 * Recursive: বাকিটা উল্টাও, তারপর পরের node-কে আমার দিকে নির্দেশ করাও।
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
    if (!head || !head->next) return head;      /* 0 বা 1টি node: আগেই উল্টানো */
    Node *new_head = reverse_rec(head->next);   /* আমার পরের সব উল্টাও */
    head->next->next = head;                    /* আমার পুরোনো next এখন আমাকে নির্দেশ করে */
    head->next = NULL;                          /* আমি নতুন শেষ node */
    return new_head;
}

/* list না বদলে উল্টো প্রিন্ট (recursion ফেরার পথে কাজ করে) */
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
