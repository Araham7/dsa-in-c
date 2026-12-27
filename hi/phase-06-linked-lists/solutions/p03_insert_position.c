/* प्रश्न 03: मान v ऐसे insert करें कि वह 1-based स्थान pos का node बने
 *             (1 = नया head, len+1 = नया tail)। ग़लत स्थानों पर 0 लौटाएँ।
 * Node ** इस्तेमाल करता है ताकि स्थान 1 पर insert कॉलर का head बदले।
 * ऐरे पर उसी ऑपरेशन से जाँचा।
 */
#include <assert.h>
#include <string.h>
#include "list_util.h"

int insert_pos(Node **head, int pos, int v)
{
    if (pos < 1) return 0;
    Node **link = head;
    for (int i = 1; i < pos; i++) {          /* link को उस पॉइंटर पर ले जाएँ जो नए node की ओर point करेगा */
        if (!*link) return 0;                /* len + 1 से आगे स्थान */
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
    for (int t = 0; t < 2000 && n < 200; t++) {           /* reference ऐरे भरने से पहले रुकें */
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
