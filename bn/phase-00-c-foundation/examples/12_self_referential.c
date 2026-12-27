/*
 * 12_self_referential.c
 * ---------------------
 * বিষয় : এমন struct যাতে নিজের টাইপের পয়েন্টার আছে।
 *         লিংকড লিস্ট, ট্রি আর গ্রাফ এর ওপরেই তৈরি।
 *
 *   head
 *    |
 *    v
 *  +----+----+    +----+----+    +----+------+
 *  | 10 |  --+--> | 20 |  --+--> | 30 | NULL |
 *  +----+----+    +----+----+    +----+------+
 *   data next
 *
 * লক্ষ করো: struct নিজেকে রাখতে পারে না (অসীম আকার), শুধু নিজের পয়েন্টার রাখতে পারে।
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    int data;
    struct node *next;   /* এখানে 'struct node' লিখতে হবে: typedef নাম এখনো তৈরি নয় */
} Node;

/* হিপে একটি নোড তৈরি করো */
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
    /* হাতে 10 -> 20 -> 30 বানাও */
    Node *head = create_node(10);
    head->next = create_node(20);
    head->next->next = create_node(30);

    /* ট্রাভার্স: NULL পর্যন্ত 'next' অনুসরণ করো */
    printf("List: ");
    for (Node *cur = head; cur != NULL; cur = cur->next)
        printf("%d -> ", cur->data);
    printf("NULL\n");

    /* প্রতিটি নোড মুক্ত করো। বর্তমানটা মুক্ত করার আগে next রেখে দাও! */
    Node *cur = head;
    while (cur != NULL) {
        Node *next = cur->next;
        free(cur);
        cur = next;
    }
    head = NULL;   /* ভালো অভ্যাস: ঝুলন্ত (dangling) পয়েন্টার রেখো না */

    /* ট্রি নোডের আভাস: দুটি সেলফ পয়েন্টার */
    struct tree_node {
        int key;
        struct tree_node *left, *right;
    } leaf = {5, NULL, NULL};
    printf("tree leaf key = %d (left=%p)\n", leaf.key, (void *)leaf.left);
    return 0;
}
