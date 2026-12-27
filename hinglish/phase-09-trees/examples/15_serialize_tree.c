/* Example 15: Binary tree ko text mein SERIALISE karo aur wapas padho.
 *
 * Explicit null markers ke saath pre-order shape ko poori tarah tay karta hai:
 *         1
 *        / \          ->  "1 2 # # 3 4 # # 5 # #"
 *       2   3
 *          / \
 *         4   5
 * Wapas padhna: ek token padho; '#' matlab NULL; warna ek node banao aur
 * uska left subtree padho, phir right subtree (likhne jaisi hi recursion).
 * Asli zindagi: game ka scene graph ya decision tree file mein save karna, tree ko
 * UART/network par bhejna.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "../solutions/tree_util.h"

typedef struct { char *s; size_t len, cap; } Buf;
static void put(Buf *b, const char *tok)
{
    size_t n = strlen(tok);
    if (b->len + n + 2 > b->cap) { b->cap = (b->cap + n + 2) * 2; b->s = realloc(b->s, b->cap); }
    memcpy(b->s + b->len, tok, n);
    b->len += n;
    b->s[b->len++] = ' ';
    b->s[b->len] = '\0';
}

static void ser(const Node *t, Buf *b)
{
    if (!t) { put(b, "#"); return; }
    char num[16];
    snprintf(num, sizeof num, "%d", t->val);
    put(b, num);
    ser(t->left, b);
    ser(t->right, b);
}
char *serialize(const Node *t) { Buf b = {NULL, 0, 0}; ser(t, &b); return b.s; }   /* caller free karta hai */

static Node *des(const char **p)
{
    while (**p == ' ') (*p)++;
    if (**p == '#') { (*p)++; return NULL; }
    char *end;
    long v = strtol(*p, &end, 10);
    *p = end;
    Node *t = new_node((int)v);
    t->left = des(p);
    t->right = des(p);
    return t;
}
Node *deserialize(const char *s) { return des(&s); }

int main(void)
{
    int a[] = {1, 2, 3, NIL, NIL, 4, 5};
    Node *t = tree_from_level(a, 7);
    char *s = serialize(t);
    printf("\"%s\"\n", s);
    assert(strcmp(s, "1 2 # # 3 4 # # 5 # # ") == 0);
    Node *back = deserialize(s);
    assert(tree_equal(t, back));
    free(s); tree_free(t); tree_free(back);

    for (int it = 0; it < 300; it++) {
        Node *r = random_tree(rnd(0, 300), -1000, 1000);   /* negative numbers aur duplicates bhi */
        char *x = serialize(r);
        Node *y = deserialize(x);
        assert(tree_equal(r, y));
        free(x); tree_free(r); tree_free(y);
    }
    printf("serialize / deserialize OK\n");
    return 0;
}
