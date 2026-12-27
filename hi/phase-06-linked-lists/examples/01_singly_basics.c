/*
 * 01_singly_basics.c
 * ------------------
 * विषय : शुरू से singly linked list: nodes बनाएँ, जोड़ें, traverse करें,
 *         गिनें, खोजें, और free करें।
 *
 *   head
 *    |
 *    v
 *  [10|*]--> [20|*]--> [30|*]--> NULL
 *  data next
 *
 * ऐरे के उलट, nodes heap में कहीं भी बिखरे होते हैं। Node k तक पहुँचने का एकमात्र
 * तरीका head से k 'next' पॉइंटर follow करना है -> access O(n) है।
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

/* 'key' वाला पहला node लौटाता है, या NULL */
Node *search(Node *head, int key)
{
    for (Node *cur = head; cur; cur = cur->next)
        if (cur->data == key) return cur;
    return NULL;
}

/* k-वाँ node (0-based) या NULL अगर list छोटी है */
Node *get(Node *head, int k)
{
    while (head && k-- > 0) head = head->next;
    return head;
}

long long sum(const Node *head) { long long s = 0; for (; head; head = head->next) s += head->data; return s; }

int main(void)
{
    /* हाथ से 10 -> 20 -> 30 बनाएँ */
    Node *head = new_node(10);
    head->next = new_node(20);
    head->next->next = new_node(30);
    print_list(head);

    assert(length(head) == 3 && length_recursive(head) == 3);
    assert(search(head, 20) == head->next && search(head, 99) == NULL);
    assert(get(head, 2)->data == 30 && get(head, 3) == NULL);
    assert(sum(head) == 60);
    printf("length = %d, sum = %lld, node at index 1 = %d\n", length(head), sum(head), get(head, 1)->data);

    free_list(&head);                 /* तीनों nodes free करता है और head = NULL सेट करता है */
    assert(head == NULL && length(head) == 0);
    return 0;
}
