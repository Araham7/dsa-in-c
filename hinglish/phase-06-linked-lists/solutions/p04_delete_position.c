/* Problem 04: 1-based position pos wala node delete karo; uski value
 *             out-parameter se return karo, ya pos galat ho to 0. Random operations
 *             har step check karne ke liye array par dohraaye jaate hain (aur valgrind leaks check karta hai).
 */
#include <assert.h>
#include <string.h>
#include "list_util.h"

int delete_pos(Node **head, int pos, int *out)
{
    if (pos < 1) return 0;
    Node **link = head;
    for (int i = 1; i < pos && *link; i++) link = &(*link)->next;
    if (!*link) return 0;
    Node *victim = *link;
    *out = victim->data;
    *link = victim->next;
    free(victim);
    return 1;
}

int main(void)
{
    int ref[300], out[300];
    for (int i = 0; i < 300; i++) ref[i] = i;
    Node *h = from_array(ref, 300);
    int n = 300, v;
    while (n > 0) {
        int pos = rnd(0, n + 1);
        int ok = delete_pos(&h, pos, &v);
        assert(ok == (pos >= 1 && pos <= n));
        if (ok) {
            assert(v == ref[pos - 1]);
            memmove(ref + pos - 1, ref + pos, (n - pos) * sizeof(int));
            n--;
        }
        assert(to_array(h, out) == n && memcmp(out, ref, n * sizeof(int)) == 0);
    }
    assert(h == NULL);
    printf("p04 OK\n");
    return 0;
}
