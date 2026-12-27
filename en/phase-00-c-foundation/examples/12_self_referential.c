/*
 * 12_self_referential.c
 * ---------------------
 * Topic : A struct that contains a POINTER to its own type.
 *         This is the building block of linked lists, trees and graphs.
 *
 *   head
 *    |
 *    v
 *  +----+----+    +----+----+    +----+------+
 *  | 10 |  --+--> | 20 |  --+--> | 30 | NULL |
 *  +----+----+    +----+----+    +----+------+
 *   data next
 *
 * NOTE: A struct cannot contain ITSELF (infinite size), only a POINTER to itself.
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    int data;
    struct node *next;   /* must write 'struct node' here: typedef name not ready yet */
} Node;

/* Create one node on the heap */
Node *create_node(int value)
{
    Node *n = malloc(sizeof(Node));
    if (n == NULL) {
        fprintf(stderr, "out of memory\n");
        exit(1);
    }
    n->data = value;
    n->next = NULL;
    return n;
}

int main(void)
{
    /* Build 10 -> 20 -> 30 by hand */
    Node *head = create_node(10);
    head->next = create_node(20);
    head->next->next = create_node(30);

    /* Traverse: follow 'next' until NULL */
    printf("List: ");
    for (Node *cur = head; cur != NULL; cur = cur->next)
        printf("%d -> ", cur->data);
    printf("NULL\n");

    /* Free every node. Save next BEFORE freeing current! */
    Node *cur = head;
    while (cur != NULL) {
        Node *next = cur->next;
        free(cur);
        cur = next;
    }
    head = NULL;   /* good habit: don't keep a dangling pointer */

    /* Preview of a tree node: two self pointers */
    struct tree_node {
        int key;
        struct tree_node *left, *right;
    } leaf = {5, NULL, NULL};
    printf("tree leaf key = %d (left=%p)\n", leaf.key, (void *)leaf.left);
    return 0;
}
