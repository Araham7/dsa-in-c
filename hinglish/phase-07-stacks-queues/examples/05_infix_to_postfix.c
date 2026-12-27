/*
 * 05_infix_to_postfix.c
 * ---------------------
 * Topic : Dijkstra ke SHUNTING-YARD algorithm se INFIX (a + b * c) ko
 *         POSTFIX (a b c * +) mein badalna.
 *
 * Postfix ko na brackets chahiye na precedence niyam - computer ise ek stack ke saath
 * left se right evaluate karta hai (example 06).
 *
 * Niyam (left se right scan):
 *   operand          -> output karo
 *   '('              -> push
 *   ')'              -> '(' tak output mein pop karo ; '(' phenk do
 *   operator op      -> jab tak top ZYADA precedence wala operator ho,
 *                       ya BARABAR precedence aur op left-associative ho,
 *                       use output mein pop karo; phir op push karo
 *   end              -> sab output mein pop karo
 * Precedence: ^ (3, right-assoc) > * / (2) > + - (1)
 *
 *   a+b*c       -> abc*+
 *   (a+b)*c     -> ab+c*
 *   a^b^c       -> abc^^   (right associative: a^(b^c))
 *   a-b-c       -> ab-c-   (left  associative: (a-b)-c)
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <assert.h>

static int prec(char op) { return op == '^' ? 3 : (op == '*' || op == '/') ? 2 : (op == '+' || op == '-') ? 1 : 0; }
static int right_assoc(char op) { return op == '^'; }

/* ek-akshar / ek-digit operands; mismatched brackets par 0 return */
int to_postfix(const char *in, char *out)
{
    char st[256];
    int top = 0, k = 0;
    for (const char *p = in; *p; p++) {
        char c = *p;
        if (c == ' ') continue;
        if (isalnum((unsigned char)c)) out[k++] = c;
        else if (c == '(') st[top++] = c;
        else if (c == ')') {
            while (top && st[top - 1] != '(') out[k++] = st[--top];
            if (!top) return 0;                    /* koi matching '(' nahi */
            top--;                                 /* '(' phenk do */
        } else {                                   /* operator */
            while (top && st[top - 1] != '(' &&
                   (prec(st[top - 1]) > prec(c) || (prec(st[top - 1]) == prec(c) && !right_assoc(c))))
                out[k++] = st[--top];
            st[top++] = c;
        }
    }
    while (top) {
        if (st[top - 1] == '(') return 0;          /* band na hua '(' */
        out[k++] = st[--top];
    }
    out[k] = '\0';
    return 1;
}

int main(void)
{
    const char *in[] = {"a+b*c", "(a+b)*c", "a^b^c", "a-b-c", "a+b*(c^d-e)^(f+g*h)-i", "((a))"};
    const char *want[] = {"abc*+", "ab+c*", "abc^^", "ab-c-", "abcd^e-fgh*+^*+i-", "a"};
    char out[256];
    for (int i = 0; i < 6; i++) {
        assert(to_postfix(in[i], out));
        printf("%-24s -> %s\n", in[i], out);
        assert(strcmp(out, want[i]) == 0);
    }
    assert(!to_postfix("(a+b", out) && !to_postfix("a+b)", out));
    return 0;
}
