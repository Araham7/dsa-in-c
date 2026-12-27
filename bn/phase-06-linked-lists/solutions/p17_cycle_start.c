/* সমস্যা 17: যে node-এ cycle শুরু তা ফেরত দাও (না থাকলে NULL), আর
 *             cycle-এর আগের node-এর সংখ্যা ("লেজ" দৈর্ঘ্য a)।
 * ধাপ 1: slow/fast মেলে। ধাপ 2: একটি পয়েন্টার head থেকে, একটি মিলন
 * বিন্দু থেকে, দুটোই এক এক ধাপ -> ঠিক a ধাপ পরে শুরুতে মেলে।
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
