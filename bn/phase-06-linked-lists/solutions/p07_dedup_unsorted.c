/* সমস্যা 07: UNSORTED list থেকে ডুপ্লিকেট সরাও, প্রতিটি মানের প্রথম
 *             উপস্থিতি রেখে (আপেক্ষিক ক্রম বজায়)।
 *   [3,1,3,2,1] -> [3,1,2]
 * (a) বাড়তি মেমরি ছাড়া: প্রতিটি node-এ একই মানের পরের node delete করো  O(n^2)
 * (b) ছোট পরিসরে মান: একটি seen[] অ্যারে                                         O(n)
 *     (Phase 8 যেকোনো মানের জন্য seen[]-কে hash set দিয়ে বদলায়।)
 */
#include <assert.h>
#include <string.h>
#include "list_util.h"

void dedup_quadratic(Node *head)
{
    for (Node *cur = head; cur; cur = cur->next)
        for (Node *run = cur; run->next; ) {
            if (run->next->data == cur->data) { Node *t = run->next; run->next = t->next; free(t); }
            else run = run->next;
        }
}

void dedup_seen(Node *head, int maxv)
{
    char *seen = calloc(maxv + 1, 1);
    if (!seen || !head) { free(seen); return; }
    seen[head->data] = 1;
    for (Node *prev = head; prev->next; ) {
        if (seen[prev->next->data]) { Node *t = prev->next; prev->next = t->next; free(t); }
        else { seen[prev->next->data] = 1; prev = prev->next; }
    }
    free(seen);
}

int main(void)
{
    int a[100], e[100];
    for (int t = 0; t < 500; t++) {
        int n = rnd(0, 100), k = 0;
        char s[51];
        memset(s, 0, sizeof s);
        for (int i = 0; i < n; i++) { a[i] = rnd(0, 50); if (!s[a[i]]) { s[a[i]] = 1; e[k++] = a[i]; } }
        Node *h = from_array(a, n);
        dedup_quadratic(h);
        assert(equals_array(h, e, k));
        free_list(&h);
        h = from_array(a, n);
        dedup_seen(h, 50);
        assert(equals_array(h, e, k));
        free_list(&h);
    }
    printf("p07 OK\n");
    return 0;
}
