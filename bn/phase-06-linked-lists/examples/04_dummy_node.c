/*
 * 04_dummy_node.c
 * ---------------
 * বিষয় : DUMMY (sentinel) head node - সবচেয়ে কাজের linked-list কৌশল।
 *
 * অনেক অপারেশনে HEAD বদলালে বিশেষ ক্ষেত্র লাগে। আসল head-এর আগে রাখা
 * dummy node মানে প্রতিটি আসল node-এর একটি predecessor, তাই একটিই
 * কোড প্রতিটি অবস্থান সামলায়। শেষে আসল list হলো dummy.next।
 *
 *   dummy --> [1] --> [2] --> [6] --> [3] --> NULL
 *   (dummy stack-এ থাকে; আমরা কখনো free করি না)
 *
 * উদাহরণ: যে node-এর মান 'v' সব সরাও। দুটি সংস্করণ তুলনা করো।
 */

#include <assert.h>
#include "list_util.h"

/* dummy ছাড়া: head-এর নিজের লুপ লাগে */
Node *remove_no_dummy(Node *head, int v)
{
    while (head && head->data == v) {          /* বিশেষ ক্ষেত্র: সামনে মিল */
        Node *t = head; head = head->next; free(t);
    }
    for (Node *cur = head; cur && cur->next; ) {
        if (cur->next->data == v) { Node *t = cur->next; cur->next = t->next; free(t); }
        else cur = cur->next;
    }
    return head;
}

/* dummy-সহ: একরূপ লুপ */
Node *remove_with_dummy(Node *head, int v)
{
    Node dummy = {0, head};                    /* list-এর সামনে stack node */
    Node *prev = &dummy;
    while (prev->next) {
        if (prev->next->data == v) { Node *t = prev->next; prev->next = t->next; free(t); }
        else prev = prev->next;
    }
    return dummy.next;                         /* (হয়তো নতুন) head */
}

int main(void)
{
    int a[] = {6, 6, 1, 2, 6, 3, 6};
    Node *x = from_array(a, 7), *y = from_array(a, 7);
    x = remove_no_dummy(x, 6);
    y = remove_with_dummy(y, 6);
    int e[] = {1, 2, 3};
    assert(equals_array(x, e, 3) && equals_array(y, e, 3));
    print_list(y);
    free_list(&x); free_list(&y);

    int all6[] = {6, 6, 6};
    y = remove_with_dummy(from_array(all6, 3), 6);
    assert(y == NULL);                         /* সব সরানো: তবুও সঠিক */
    return 0;
}
