/*
 * 04_dummy_node.c
 * ---------------
 * विषय : DUMMY (sentinel) head node - सबसे काम की linked-list तरकीब।
 *
 * बहुत ऑपरेशनों को HEAD बदलने पर विशेष मामला चाहिए। असली head से पहले रखा
 * dummy node का अर्थ हर असली node का एक predecessor है, इसलिए एक ही
 * कोड हर स्थान सँभालता है। अंत में, असली list dummy.next है।
 *
 *   dummy --> [1] --> [2] --> [6] --> [3] --> NULL
 *   (dummy stack पर रहता है; हम उसे कभी free नहीं करते)
 *
 * उदाहरण: हर वह node हटाएँ जिसका मान 'v' है। दोनों संस्करणों की तुलना करें।
 */

#include <assert.h>
#include "list_util.h"

/* बिना dummy: head को अपना लूप चाहिए */
Node *remove_no_dummy(Node *head, int v)
{
    while (head && head->data == v) {          /* विशेष मामला: आगे मेल */
        Node *t = head; head = head->next; free(t);
    }
    for (Node *cur = head; cur && cur->next; ) {
        if (cur->next->data == v) { Node *t = cur->next; cur->next = t->next; free(t); }
        else cur = cur->next;
    }
    return head;
}

/* dummy के साथ: एक जैसा लूप */
Node *remove_with_dummy(Node *head, int v)
{
    Node dummy = {0, head};                    /* list के आगे stack node */
    Node *prev = &dummy;
    while (prev->next) {
        if (prev->next->data == v) { Node *t = prev->next; prev->next = t->next; free(t); }
        else prev = prev->next;
    }
    return dummy.next;                         /* (शायद नया) head */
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
    assert(y == NULL);                         /* सब हटा दिया: फिर भी सही */
    return 0;
}
