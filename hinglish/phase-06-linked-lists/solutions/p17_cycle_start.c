/* Problem 17: Woh node return karo jahan cycle shuru hoti hai (na ho to NULL), aur
 *             cycle se PEHLE ke nodes ki sankhya ("poonchh" length a).
 * Charan 1: slow/fast milte hain. Charan 2: ek pointer head se, ek milne ke
 * point se, dono ek-ek step -> woh theek a steps ke baad shuruaat par milte hain.
 */
#include <assert.h>
#include "list_util.h"

Node *cycle_start(Node *h, int *tail_len)
{
    Node *s = h, *f = h;
    *tail_len = -1;
    while (f && f->next) {
        s = s->next; f = f->next->next;
        if (s == f) {
            Node *p = h;
            int a = 0;
            while (p != s) { p = p->next; s = s->next; a++; }
            *tail_len = a;
            return p;
        }
    }
    return NULL;
}

int main(void)
{
    int a[60], tl;
    for (int n = 1; n <= 60; n++)
        for (int pos = -1; pos < n; pos++) {
            for (int i = 0; i < n; i++) a[i] = i;
            Node *h = from_array(a, n), *tail = h, *entry = h;
            while (tail->next) tail = tail->next;
            for (int i = 0; i < pos; i++) entry = entry->next;
            if (pos >= 0) tail->next = entry;
            Node *st = cycle_start(h, &tl);
            if (pos < 0) assert(st == NULL && tl == -1);
            else assert(st == entry && tl == pos);
            tail->next = NULL;
            free_list(&h);
        }
    printf("p17 OK\n");
    return 0;
}
