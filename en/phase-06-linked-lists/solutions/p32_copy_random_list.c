/* Problem 32: Deep copy of a list where every node also has a 'random' pointer
 *             to any node of the list (or NULL). O(n) time, O(1) extra space.
 * Interleaving trick:
 *   1. after every original X insert its copy X':   A A' B B' C C'
 *   2. X'->random = X->random ? X->random->next : NULL   (the copy of the target)
 *   3. split the interleaved list back into the original and the copy
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

typedef struct rnode { int val; struct rnode *next, *random; } RNode;

static RNode *mk(int v) { RNode *n = malloc(sizeof *n); if (!n) exit(1); n->val = v; n->next = n->random = NULL; return n; }

RNode *copy_random(RNode *head)
{
    for (RNode *c = head; c; c = c->next->next) {           /* 1. interleave */
        RNode *cp = mk(c->val);
        cp->next = c->next;
        c->next = cp;
    }
    for (RNode *c = head; c; c = c->next->next)             /* 2. random pointers */
        c->next->random = c->random ? c->random->next : NULL;
    RNode dummy = {0, NULL, NULL}, *t = &dummy;
    for (RNode *c = head; c; c = c->next) {                 /* 3. split */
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
            assert(o && c && o != c && o->val == c->val);               /* new nodes, same values */
            assert(o == nodes[i] && o->next == (i + 1 < n ? nodes[i + 1] : NULL));   /* original restored */
            if (!o->random) assert(!c->random);
            else {                                                       /* copy's random points INTO the copy */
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
