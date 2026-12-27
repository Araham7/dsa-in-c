/* Problem 12: LEVEL order mein serialise / deserialise (LeetCode text format):
 *   "[1,2,3,null,null,4,5]"   (aakhri nulls kaat diye jaate hain)
 * Serialise: BFS jo NULL children bhi enqueue karta hai aur unke liye "null" likhta hai;
 * phir aakhri "null"s hatao.  Deserialise: numbers ko ek int
 * array mein parse karo (null ke liye NIL) aur queue-based builder dobara use karo.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "tree_util.h"

char *serialize_level(const Node *t)
{
    int n = tree_size(t), cap = 2 * n + 2, head = 0, tail = 0;
    const Node **q = malloc(cap * sizeof *q);
    char *out = malloc(16 * cap + 4);
    int *tok = malloc(cap * sizeof(int)), nt = 0;
    if (t) q[tail++] = t;
    while (head < tail) {
        const Node *p = q[head++];
        if (!p) { tok[nt++] = NIL; continue; }
        tok[nt++] = p->val;
        q[tail++] = p->left;                           /* NULLs bhi queue mein jaate hain */
        q[tail++] = p->right;
    }
    while (nt && tok[nt - 1] == NIL) nt--;             /* aakhri nulls kaato */
    strcpy(out, "[");
    for (int i = 0; i < nt; i++) {
        if (i) strcat(out, ",");
        if (tok[i] == NIL) strcat(out, "null"); else sprintf(out + strlen(out), "%d", tok[i]);
    }
    strcat(out, "]");
    free(q); free(tok);
    return out;
}

Node *deserialize_level(const char *s)
{
    int cap = (int)strlen(s) + 1, n = 0;
    int *a = malloc(cap * sizeof(int));
    for (const char *p = s + 1; *p && *p != ']'; ) {
        if (*p == ',') { p++; continue; }
        if (*p == 'n') { a[n++] = NIL; p += 4; }
        else { char *e; a[n++] = (int)strtol(p, &e, 10); p = e; }
    }
    Node *t = tree_from_level(a, n);
    free(a);
    return t;
}

int main(void)
{
    int a[] = {1, 2, 3, NIL, NIL, 4, 5};
    Node *t = tree_from_level(a, 7);
    char *s = serialize_level(t);
    assert(strcmp(s, "[1,2,3,null,null,4,5]") == 0);
    Node *b = deserialize_level(s);
    assert(tree_equal(t, b));
    free(s); tree_free(t); tree_free(b);
    s = serialize_level(NULL); assert(strcmp(s, "[]") == 0); assert(deserialize_level(s) == NULL); free(s);
    for (int it = 0; it < 300; it++) {
        Node *r = random_tree(rnd(0, 200), -500, 500);
        char *x = serialize_level(r);
        Node *y = deserialize_level(x);
        assert(tree_equal(r, y));
        free(x); tree_free(r); tree_free(y);
    }
    printf("p12 OK\n");
    return 0;
}
