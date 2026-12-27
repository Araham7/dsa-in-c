/*
 * 04_dummy_node.c
 * ---------------
 * Topic : DUMMY (sentinel) head node - sabse kaam ki linked-list trick.
 *
 * Bahut operations ko HEAD badalne par special case chahiye. Asli head se PEHLE rakha
 * dummy node ka matlab har asli node ka ek predecessor hai, isliye ek hi
 * code har position sambhalta hai. Aakhir mein, asli list dummy.next hai.
 *
 *   dummy --> [1] --> [2] --> [6] --> [3] --> NULL
 *   (dummy stack par rehta hai; hum use kabhi free nahi karte)
 *
 * Udaharan: har woh node hatao jiski value 'v' hai. Dono versions compare karo.
 */

#include <assert.h>
#include "list_util.h"

/* bina dummy: head ko apna loop chahiye */
Node *remove_no_dummy(Node *head, int v)
{
    while (head && head->data == v) {          /* special case: aage matches */
        Node *t = head; head = head->next; free(t);
    }
    for (Node *cur = head; cur && cur->next; ) {
        if (cur->next->data == v) { Node *t = cur->next; cur->next = t->next; free(t); }
        else cur = cur->next;
    }
    return head;
}

/* dummy ke saath: ek jaisa loop */
Node *remove_with_dummy(Node *head, int v)
{
    Node dummy = {0, head};                    /* list ke aage stack node */
    Node *prev = &dummy;
    while (prev->next) {
        if (prev->next->data == v) { Node *t = prev->next; prev->next = t->next; free(t); }
        else prev = prev->next;
    }
    return dummy.next;                         /* (shayad naya) head */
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
    assert(y == NULL);                         /* sab hata diya: phir bhi sahi */
    return 0;
}
