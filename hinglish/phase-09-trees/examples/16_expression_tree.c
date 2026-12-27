/* Example 16: EXPRESSION TREE - andar operators, leaves par numbers.
 *
 *   (3 + 4) * (5 - 2)              *
 *                                /   \
 *                               +     -
 *                              / \   / \
 *                             3   4 5   2
 *   post-order traversal = postfix "3 4 + 5 2 - *"   (Phase 7!)
 *   pre-order            = prefix  "* + 3 4 - 5 2"
 *   in-order + brackets  = infix   "((3+4)*(5-2))"
 *   evaluate             = post-order: dono children evaluate karo, phir operator lagao
 * Postfix se TREES KE STACK ke saath banao: number -> leaf push; operator ->
 * right pop, left pop, un children ke saath naya node push.
 * Compilers theek yahi banaate hain (ek "abstract syntax tree").
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <assert.h>

typedef struct E { char op; long long num; struct E *l, *r; } E;      /* op == 0 matlab number leaf */

E *from_postfix(const char *s)
{
    E *st[128];
    int top = 0;
    char buf[256];
    strcpy(buf, s);
    for (char *t = strtok(buf, " "); t; t = strtok(NULL, " ")) {
        E *e = calloc(1, sizeof *e);
        if (isdigit((unsigned char)t[0])) e->num = atoll(t);
        else { e->op = t[0]; e->r = st[--top]; e->l = st[--top]; }    /* right aakhir mein push hua tha */
        st[top++] = e;
    }
    return st[0];
}

long long eval(const E *e)
{
    if (!e->op) return e->num;
    long long a = eval(e->l), b = eval(e->r);
    switch (e->op) { case '+': return a + b; case '-': return a - b; case '*': return a * b; default: return a / b; }
}

void to_infix(const E *e, char *out)
{
    if (!e->op) { sprintf(out + strlen(out), "%lld", e->num); return; }
    strcat(out, "(");
    to_infix(e->l, out);
    sprintf(out + strlen(out), "%c", e->op);
    to_infix(e->r, out);
    strcat(out, ")");
}
void to_prefix(const E *e, char *out)
{
    if (!e->op) { sprintf(out + strlen(out), "%lld ", e->num); return; }
    sprintf(out + strlen(out), "%c ", e->op);
    to_prefix(e->l, out);
    to_prefix(e->r, out);
}
void efree(E *e) { if (!e) return; efree(e->l); efree(e->r); free(e); }

int main(void)
{
    E *e = from_postfix("3 4 + 5 2 - *");
    char in[256] = "", pre[256] = "";
    to_infix(e, in);
    to_prefix(e, pre);
    printf("infix  %s\nprefix %s\nvalue  %lld\n", in, pre, eval(e));
    assert(eval(e) == 21 && strcmp(in, "((3+4)*(5-2))") == 0 && strcmp(pre, "* + 3 4 - 5 2 ") == 0);
    efree(e);
    e = from_postfix("10 2 8 * + 3 -");
    assert(eval(e) == 23);
    efree(e);
    printf("expression tree OK\n");
    return 0;
}
