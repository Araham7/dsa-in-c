/*
 * 12_self_referential.c
 * ---------------------
 * Topic : Ek struct jismein APNE hi type ka POINTER hai.
 *         Linked lists, trees aur graphs isi par bante hain.
 *
 *   head
 *    |
 *    v
 *  +----+----+    +----+----+    +----+------+
 *  | 10 |  --+--> | 20 |  --+--> | 30 | NULL |
 *  +----+----+    +----+----+    +----+------+
 *   data next
 *
 * NOTE: Struct KHUD ko nahi rakh sakta (anant size), sirf apna POINTER rakh sakta hai.
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    int data;
    struct node *next;   /* yahan 'struct node' likhna padega: typedef wala naam abhi taiyaar nahi */
} Node;

/* Heap par ek node banao */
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
    /* Haath se 10 -> 20 -> 30 banao */
    Node *head = create_node(10);
    head->next = create_node(20);
    head->next->next = create_node(30);

    /* Traverse: NULL tak 'next' follow karo */
    printf("List: ");
    for (Node *cur = head; cur != NULL; cur = cur->next)
        printf("%d -> ", cur->data);
    printf("NULL\n");

    /* Har node free karo. Current free karne se PEHLE next save karo! */
    Node *cur = head;
    while (cur != NULL) {
        Node *next = cur->next;
        free(cur);
        cur = next;
    }
    head = NULL;   /* achhi aadat: latakta (dangling) pointer mat rakho */

    /* Tree node ki jhalak: do self pointers */
    struct tree_node {
        int key;
        struct tree_node *left, *right;
    } leaf = {5, NULL, NULL};
    printf("tree leaf key = %d (left=%p)\n", leaf.key, (void *)leaf.left);
    return 0;
}
