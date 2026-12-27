/* সমস্যা 36: Circular singly linked list-কে (প্রায়) সমান আকারের দুটি circular
 *             list-এ ভাঙো; বিজোড় হলে প্রথমটি বাড়তি node পায়।
 *   বৃত্ত 1 2 3 4 5  ->  বৃত্ত 1 2 3  আর বৃত্ত 4 5
 * বৃত্তে slow/fast (fast ঘুরে আসার আগে থামো), তারপর আবার জোড়ো।
 */
#include <assert.h>
#include "list_util.h"

void split_circle(Node *head, Node **h1, Node **h2)
{
    *h1 = *h2 = NULL;
    if (!head) return;
    if (head->next == head) { *h1 = head; return; }
    Node *slow = head, *fast = head;
    while (fast->next != head && fast->next->next != head) { slow = slow->next; fast = fast->next->next; }
    if (fast->next->next == head) fast = fast->next;     /* জোড় গণনা: fast শেষ node পর্যন্ত */
    *h1 = head;
    *h2 = slow->next;
    fast->next = slow->next;                              /* দ্বিতীয় বৃত্ত বন্ধ করো */
    slow->next = head;                                    /* প্রথম বৃত্ত বন্ধ করো */
}

static int circ_to_array(Node *h, int *out)
{
    int k = 0;
    if (!h) return 0;
    Node *c = h;
    do { out[k++] = c->data; c = c->next; } while (c != h);
    return k;
}
static void circ_free(Node *h) { if (!h) return; Node *c = h->next; while (c != h) { Node *n = c->next; free(c); c = n; } free(h); }

int main(void)
{
    int a[40], o1[40], o2[40];
    for (int n = 0; n <= 40; n++) {
        for (int i = 0; i < n; i++) a[i] = i;
        Node *h = from_array(a, n), *t = h;
        if (h) { while (t->next) t = t->next; t->next = h; }        /* circular করো */
        Node *h1, *h2;
        split_circle(h, &h1, &h2);
        int k1 = circ_to_array(h1, o1), k2 = circ_to_array(h2, o2);
        assert(k1 == (n + 1) / 2 && k2 == n / 2);
        for (int i = 0; i < k1; i++) assert(o1[i] == i);
        for (int i = 0; i < k2; i++) assert(o2[i] == k1 + i);
        circ_free(h1); circ_free(h2);
    }
    printf("p36 OK\n");
    return 0;
}
