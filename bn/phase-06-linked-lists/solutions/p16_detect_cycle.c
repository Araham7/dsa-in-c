/* সমস্যা 16: Cycle শনাক্ত করো (Floyd)। সাথে: একটি "visited marking" বিকল্প যা
 *             node সাময়িক ঘুরিয়ে আবার ঠিক করে, এখানে চলবে না -
 *             Floyd-এ বাড়তি মেমরি লাগে না আর list বদলায় না।
 * পরীক্ষার list cycle-সহ ও ছাড়া বানানো হয়; পরে list
 * অপরিবর্তিত কিনা যাচাই হয়।
 */
#include <assert.h>
#include "list_util.h"

int has_cycle(const Node *h)
{
    const Node *s = h, *f = h;
    while (f && f->next) {
        s = s->next;
        f = f->next->next;
        if (s == f) return 1;
    }
    return 0;
}

int main(void)
{
    int a[50];
    for (int t = 0; t < 500; t++) {
        int n = rnd(1, 50), pos = rnd(-1, n - 1);
        for (int i = 0; i < n; i++) a[i] = i;
        Node *h = from_array(a, n), *tail = h, *entry = h;
        while (tail->next) tail = tail->next;
        for (int i = 0; i < pos; i++) entry = entry->next;
        if (pos >= 0) tail->next = entry;
        assert(has_cycle(h) == (pos >= 0));
        tail->next = NULL;
        assert(equals_array(h, a, n));           /* অছোঁয়া */
        free_list(&h);
    }
    printf("p16 OK\n");
    return 0;
}
