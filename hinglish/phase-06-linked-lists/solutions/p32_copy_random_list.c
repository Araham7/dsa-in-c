/* Problem 32: Aisi list ki deep copy jismein har node ka ek 'random' pointer bhi hai
 *             jo list ke kisi bhi node (ya NULL) ki taraf hai. O(n) time, O(1) extra space.
 * Beech-beech mein rakhne ki trick:
 *   1. har original X ke baad uski copy X' daalo:   A A' B B' C C'
 *   2. X'->random = X->random ? X->random->next : NULL   (target ki copy)
 *   3. beech-beech wali list ko wapas original aur copy mein alag karo
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

typedef struct rnode { int val; struct rnode *next, *random; } RNode;

static RNode *mk(int v) { RNode *n = malloc(sizeof *n); if (!n) exit(1); n->val = v; n->next = n->random = NULL; return n; }

RNode *copy_random(RNode *head)
{
    for (RNode *c = head; c; c = c->next->next) {           /* 1. beech-beech mein */
        RNode *cp = mk(c->val);
        cp->next = c->next;
        c->next = cp;
    }
    for (RNode *c = head; c; c = c->next->next)             /* 2. random pointers */
        c->next->random = c->random ? c->random->next : NULL;
    RNode dummy = {0, NULL, NULL}, *t = &dummy;
    for (RNode *c = head; c; c = c->next) {                 /* 3. alag karo */
        RNode *cp = c->next;
        c->next = cp->next;
        t->next = cp;
        t = cp;
    }
    return dummy.next;
}

static unsigned s = 12345;
static int r(int n) { s = s * 1103515245u + 12345u; return (int)((s >> 16) % (unsigned)n); }

int main(void)
{
    for (int t = 0; t < 300; t++) {
        int n = r(30);
        RNode *nodes[30], *head = NULL;
        for (int i = 0; i < n; i++) nodes[i] = mk(r(100));
        for (int i = 0; i < n; i++) { nodes[i]->next = i + 1 < n ? nodes[i + 1] : NULL; nodes[i]->random = r(4) ? nodes[r(n)] : NULL; }
        if (n) head = nodes[0];
        RNode *cp = copy_random(head);
        int i = 0;
        for (RNode *o = head, *c = cp; o || c; o = o->next, c = c->next, i++) {
            assert(o && c && o != c && o->val == c->val);               /* naye nodes, wahi values */
            assert(o == nodes[i] && o->next == (i + 1 < n ? nodes[i + 1] : NULL));   /* original wapas theek */
            if (!o->random) assert(!c->random);
            else {                                                       /* copy ka random copy KE ANDAR point karta hai */
                int target = 0;
                while (nodes[target] != o->random) target++;
                RNode *ct = cp;
                for (int k = 0; k < target; k++) ct = ct->next;
                assert(c->random == ct);
            }
        }
        for (int k = 0; k < n; k++) free(nodes[k]);
        while (cp) { RNode *nx = cp->next; free(cp); cp = nx; }
    }
    printf("p32 OK\n");
    return 0;
}
