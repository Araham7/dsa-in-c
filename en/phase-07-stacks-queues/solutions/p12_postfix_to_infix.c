/* Problem 12: Convert postfix back to a FULLY PARENTHESISED infix expression.
 *   "a b c * +" -> "(a+(b*c))"
 * A stack of STRINGS: operand -> push it; operator -> pop b, pop a,
 * push "(" a op b ")".  Single-character operands.
 */
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <assert.h>

void postfix_to_infix(const char *p, char *out)
{
    static char st[64][256];
    int top = 0;
    for (; *p; p++) {
        if (*p == ' ') continue;
        if (isalnum((unsigned char)*p)) { st[top][0] = *p; st[top][1] = '\0'; top++; }
        else {
            char tmp[600];                                     /* big enough for "(" a op b ")" */
            const char *b = st[--top], *a = st[--top];
            snprintf(tmp, sizeof tmp, "(%s%c%s)", a, *p, b);
            snprintf(st[top++], 256, "%.255s", tmp);            /* a, b slots are reused - copy last */
        }
    }
    strcpy(out, st[0]);
}

int main(void)
{
    char out[256];
    postfix_to_infix("abc*+", out);        assert(strcmp(out, "(a+(b*c))") == 0);
    postfix_to_infix("ab+c*", out);        assert(strcmp(out, "((a+b)*c)") == 0);
    postfix_to_infix("ab-c-", out);        assert(strcmp(out, "((a-b)-c)") == 0);
    postfix_to_infix("abcd^e-fgh*+^*+i-", out);
    printf("%s\n", out);
    assert(strcmp(out, "((a+(b*(((c^d)-e)^(f+(g*h)))))-i)") == 0);
    printf("p12 OK\n");
    return 0;
}
