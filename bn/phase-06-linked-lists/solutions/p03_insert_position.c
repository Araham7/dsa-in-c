/* সমস্যা 03: মান v এমনভাবে insert করো যাতে তা 1-based অবস্থান pos-এর node হয়
 *             (1 = নতুন head, len+1 = নতুন tail)। অবৈধ অবস্থানে 0 ফেরত।
 * Node ** ব্যবহার করে যাতে অবস্থান 1-এ insert কলারের head বদলায়।
 * অ্যারেতে একই অপারেশনে যাচাই।
 */
#include <assert.h>
#include <string.h>
#include "list_util.h"

int insert_pos(Node **head, int pos, int v)
{
    if (pos < 1) return 0;
    Node **link = head;
    for (int i = 1; i < pos; i++) {          /* link-কে সেই পয়েন্টারে নাও যা নতুন node-কে নির্দেশ করবে */
        if (!*link) return 0;                /* len + 1-এর পরের অবস্থান */
        link = &(*link)->next;
    }
    Node *n = new_node(v);
    n->next = *link;
    *link = n;
    return 1;
}

int main(void)
{
    int ref[200], n = 0, out[200];
    Node *h = NULL;
    for (int t = 0; t < 2000 && n < 200; t++) {           /* reference অ্যারে ভরার আগে থামো */
        int pos = rnd(0, n + 2), v = rnd(0, 99);
        int ok = insert_pos(&h, pos, v);
        int valid = pos >= 1 && pos <= n + 1;
        assert(ok == valid);
        if (valid) { memmove(ref + pos, ref + pos - 1, (n - pos + 1) * sizeof(int)); ref[pos - 1] = v; n++; }
        assert(to_array(h, out) == n && memcmp(out, ref, n * sizeof(int)) == 0);
    }
    assert(n == 200);
    free_list(&h);
    printf("p03 OK\n");
    return 0;
}
