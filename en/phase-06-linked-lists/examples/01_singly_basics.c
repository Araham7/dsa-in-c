/*
 * 01_singly_basics.c
 * ------------------
 * Topic : A singly linked list from scratch: create nodes, link them, traverse,
 *         count, search, and free.
 *
 *   head
 *    |
 *    v
 *  [10|*]--> [20|*]--> [30|*]--> NULL
 *  data next
 *
 * Unlike an array, the nodes are scattered anywhere in the heap. The ONLY way
 * to reach node k is to follow k 'next' pointers from the head -> access is O(n).
 */

#include <assert.h>
#include "list_util.h"

int length(const Node *head)
{
    int n = 0;
    for (const Node *cur = head; cur != NULL; cur = cur->next) n++;   /* the traversal pattern */
    return n;
}

int length_recursive(const Node *head) { return head ? 1 + length_recursive(head->next) : 0; }

/* returns the first node holding 'key', or NULL */
Node *search(Node *head, int key)
{
    for (Node *cur = head; cur; cur = cur->next)
        if (cur->data == key) return cur;
    return NULL;
}

/* k-th node (0-based) or NULL if the list is shorter */
Node *get(Node *head, int k)
{
    while (head && k-- > 0) head = head->next;
    return head;
}

long long sum(const Node *head) { long long s = 0; for (; head; head = head->next) s += head->data; return s; }

int main(void)
{
    /* build 10 -> 20 -> 30 by hand */
    Node *head = new_node(10);
    head->next = new_node(20);
    head->next->next = new_node(30);
    print_list(head);

    assert(length(head) == 3 && length_recursive(head) == 3);
    assert(search(head, 20) == head->next && search(head, 99) == NULL);
    assert(get(head, 2)->data == 30 && get(head, 3) == NULL);
    assert(sum(head) == 60);
    printf("length = %d, sum = %lld, node at index 1 = %d\n", length(head), sum(head), get(head, 1)->data);

    free_list(&head);                 /* frees all three nodes and sets head = NULL */
    assert(head == NULL && length(head) == 0);
    return 0;
}
