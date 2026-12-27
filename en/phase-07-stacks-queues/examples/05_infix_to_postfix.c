/*
 * 05_infix_to_postfix.c
 * ---------------------
 * Topic : Converting INFIX (a + b * c) to POSTFIX (a b c * +) with
 *         Dijkstra's SHUNTING-YARD algorithm.
 *
 * Postfix needs no brackets and no precedence rules - a computer evaluates it
 * left to right with one stack (example 06).
 *
 * Rules (scan left to right):
 *   operand          -> output it
 *   '('              -> push
 *   ')'              -> pop to output until '(' ; discard the '('
 *   operator op      -> while the top is an operator with HIGHER precedence,
 *                       or EQUAL precedence and op is left-associative,
 *                       pop it to output; then push op
 *   end              -> pop everything to output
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

/* single-letter / single-digit operands; returns 0 on mismatched brackets */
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
            if (!top) return 0;                    /* no matching '(' */
            top--;                                 /* discard '(' */
        } else {                                   /* operator */
            while (top && st[top - 1] != '(' &&
                   (prec(st[top - 1]) > prec(c) || (prec(st[top - 1]) == prec(c) && !right_assoc(c))))
                out[k++] = st[--top];
            st[top++] = c;
        }
    }
    while (top) {
        if (st[top - 1] == '(') return 0;          /* unclosed '(' */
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
