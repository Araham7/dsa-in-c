/* Problem 03: Value v aise insert karo ki woh 1-based position pos ka node bane
 *             (1 = naya head, len+1 = naya tail). Galat positions par 0 return.
 * Node ** use karta hai taaki position 1 par insert caller ka head badle.
 * Array par usi operation se check kiya.
 */
#include <assert.h>
#include <string.h>
#include "list_util.h"

int insert_pos(Node **head, int pos, int v)
{
    if (pos < 1) return 0;
    Node **link = head;
    for (int i = 1; i < pos; i++) {          /* link ko us pointer par le jao jo naye node ki taraf point karega */
        if (!*link) return 0;                /* len + 1 se aage position */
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
    for (int t = 0; t < 2000 && n < 200; t++) {           /* reference array bharne se pehle ruko */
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
