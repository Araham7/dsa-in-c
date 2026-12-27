/*
 * 01_singly_basics.c
 * ------------------
 * বিষয় : গোড়া থেকে singly linked list: node বানাও, জোড়ো, traverse করো,
 *         গোনো, খোঁজো, আর free করো।
 *
 *   head
 *    |
 *    v
 *  [10|*]--> [20|*]--> [30|*]--> NULL
 *  data next
 *
 * অ্যারের উল্টো, node heap-এ যেখানে-সেখানে ছড়ানো। Node k-তে পৌঁছানোর একমাত্র
 * উপায় head থেকে k-টি 'next' পয়েন্টার অনুসরণ -> অ্যাক্সেস O(n)।
 */

#include <assert.h>
#include "list_util.h"

int length(const Node *head)
{
    int n = 0;
    for (const Node *cur = head; cur != NULL; cur = cur->next) n++;   /* traversal pattern */
    return n;
}

int length_recursive(const Node *head) { return head ? 1 + length_recursive(head->next) : 0; }

/* 'key'-ওয়ালা প্রথম node ফেরত দেয়, বা NULL */
Node *search(Node *head, int key)
{
    for (Node *cur = head; cur; cur = cur->next)
        if (cur->data == key) return cur;
    return NULL;
}

/* k-তম node (0-based) বা NULL যদি list ছোট */
Node *get(Node *head, int k)
{
    while (head && k-- > 0) head = head->next;
    return head;
}

long long sum(const Node *head) { long long s = 0; for (; head; head = head->next) s += head->data; return s; }

int main(void)
{
    /* হাতে 10 -> 20 -> 30 বানাও */
    Node *head = new_node(10);
    head->next = new_node(20);
    head->next->next = new_node(30);
    print_list(head);

    assert(length(head) == 3 && length_recursive(head) == 3);
    assert(search(head, 20) == head->next && search(head, 99) == NULL);
    assert(get(head, 2)->data == 30 && get(head, 3) == NULL);
    assert(sum(head) == 60);
    printf("length = %d, sum = %lld, node at index 1 = %d\n", length(head), sum(head), get(head, 1)->data);

    free_list(&head);                 /* তিনটি node free করে আর head = NULL সেট করে */
    assert(head == NULL && length(head) == 0);
    return 0;
}
