/*
 * 01_singly_basics.c
 * ------------------
 * Topic : Shuru se singly linked list: nodes banao, jodo, traverse karo,
 *         gino, search karo, aur free karo.
 *
 *   head
 *    |
 *    v
 *  [10|*]--> [20|*]--> [30|*]--> NULL
 *  data next
 *
 * Array ke ulat, nodes heap mein kahin bhi bikhre hote hain. Node k tak pahunchne ka EKMAATRA
 * tareeka head se k 'next' pointers follow karna hai -> access O(n) hai.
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

/* 'key' wala pehla node return karta hai, ya NULL */
Node *search(Node *head, int key)
{
    for (Node *cur = head; cur; cur = cur->next)
        if (cur->data == key) return cur;
    return NULL;
}

/* k-th node (0-based) ya NULL agar list chhoti hai */
Node *get(Node *head, int k)
{
    while (head && k-- > 0) head = head->next;
    return head;
}

long long sum(const Node *head) { long long s = 0; for (; head; head = head->next) s += head->data; return s; }

int main(void)
{
    /* haath se 10 -> 20 -> 30 banao */
    Node *head = new_node(10);
    head->next = new_node(20);
    head->next->next = new_node(30);
    print_list(head);

    assert(length(head) == 3 && length_recursive(head) == 3);
    assert(search(head, 20) == head->next && search(head, 99) == NULL);
    assert(get(head, 2)->data == 30 && get(head, 3) == NULL);
    assert(sum(head) == 60);
    printf("length = %d, sum = %lld, node at index 1 = %d\n", length(head), sum(head), get(head, 1)->data);

    free_list(&head);                 /* teeno nodes free karta hai aur head = NULL set karta hai */
    assert(head == NULL && length(head) == 0);
    return 0;
}
