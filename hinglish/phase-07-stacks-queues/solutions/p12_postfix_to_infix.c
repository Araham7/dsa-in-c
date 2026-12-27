/* Problem 12: Postfix ko wapas POORI TARAH BRACKET wale infix expression mein badlo.
 *   "a b c * +" -> "(a+(b*c))"
 * STRINGS ka stack: operand -> push karo; operator -> b pop, a pop,
 * "(" a op b ")" push karo.  Ek-character operands.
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
            char tmp[600];                                     /* "(" a op b ")" ke liye kaafi bada */
            const char *b = st[--top], *a = st[--top];
            snprintf(tmp, sizeof tmp, "(%s%c%s)", a, *p, b);
            snprintf(st[top++], 256, "%.255s", tmp);            /* a, b slots dobara use hote hain - aakhir mein copy karo */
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
