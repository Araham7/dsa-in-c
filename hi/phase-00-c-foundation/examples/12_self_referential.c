/*
 * 12_self_referential.c
 * ---------------------
 * विषय : एक struct जिसमें अपने ही टाइप का पॉइंटर है।
 *         लिंक्ड लिस्ट, ट्री और ग्राफ़ इसी पर बनते हैं।
 *
 *   head
 *    |
 *    v
 *  +----+----+    +----+----+    +----+------+
 *  | 10 |  --+--> | 20 |  --+--> | 30 | NULL |
 *  +----+----+    +----+----+    +----+------+
 *   data next
 *
 * ध्यान दें: struct ख़ुद को नहीं रख सकता (अनंत आकार), सिर्फ़ अपना पॉइंटर रख सकता है।
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    int data;
    struct node *next;   /* यहाँ 'struct node' लिखना होगा: typedef वाला नाम अभी तैयार नहीं */
} Node;

/* हीप पर एक नोड बनाएँ */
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
    /* हाथ से 10 -> 20 -> 30 बनाएँ */
    Node *head = create_node(10);
    head->next = create_node(20);
    head->next->next = create_node(30);

    /* ट्रैवर्स: NULL तक 'next' का पीछा करें */
    printf("List: ");
    for (Node *cur = head; cur != NULL; cur = cur->next)
        printf("%d -> ", cur->data);
    printf("NULL\n");

    /* हर नोड मुक्त करें। वर्तमान को मुक्त करने से पहले next सहेजें! */
    Node *cur = head;
    while (cur != NULL) {
        Node *next = cur->next;
        free(cur);
        cur = next;
    }
    head = NULL;   /* अच्छी आदत: लटकता (dangling) पॉइंटर न रखें */

    /* ट्री नोड की झलक: दो सेल्फ़ पॉइंटर */
    struct tree_node {
        int key;
        struct tree_node *left, *right;
    } leaf = {5, NULL, NULL};
    printf("tree leaf key = %d (left=%p)\n", leaf.key, (void *)leaf.left);
    return 0;
}
