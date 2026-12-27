/* সমস্যা 24: x-এর চারপাশে partition: সব node < x আসে node >= x-এর আগে,
 *             দুই অংশেই মূল আপেক্ষিক ক্রম রেখে (stable)।
 *   [1,4,3,2,5,2], x = 3 -> [1,2,2,4,3,5]
 * দুটি dummy দুটি list বানায়; জোড়ো; দ্বিতীয় list শেষ করো।
 */
#include <assert.h>
#include "list_util.h"

Node *partition(Node *head, int x)
{
    Node small = {0, NULL}, big = {0, NULL}, *s = &small, *b = &big;
    for (; head; head = head->next) {
        if (head->data < x) { s->next = head; s = head; }
        else                { b->next = head; b = head; }
    }
    b->next = NULL;              /* জরুরি: শেষ বড় node এখনো পুরোনো list-এ নির্দেশ করতে পারে */
    s->next = big.next;
    return small.next;
}

int main(void)
{
    int a[] = {1, 4, 3, 2, 5, 2}, e[] = {1, 2, 2, 4, 3, 5};
    Node *h = partition(from_array(a, 6), 3);
    assert(equals_array(h, e, 6));
    free_list(&h);
    int r[80], w[80];
    for (int t = 0; t < 500; t++) {
        int n = rnd(0, 80), x = rnd(0, 10), k = 0;
        for (int i = 0; i < n; i++) r[i] = rnd(0, 10);
        for (int i = 0; i < n; i++) if (r[i] < x) w[k++] = r[i];
        for (int i = 0; i < n; i++) if (r[i] >= x) w[k++] = r[i];
        h = partition(from_array(r, n), x);
        assert(equals_array(h, w, n));
        free_list(&h);
    }
    printf("p24 OK\n");
    return 0;
}
