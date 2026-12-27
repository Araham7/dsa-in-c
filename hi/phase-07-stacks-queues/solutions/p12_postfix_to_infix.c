/* प्रश्न 12: Postfix को वापस पूरी तरह कोष्ठक वाले infix expression में बदलें।
 *   "a b c * +" -> "(a+(b*c))"
 * स्ट्रिंग का stack: operand -> push करें; operator -> b pop, a pop,
 * "(" a op b ")" push करें।  एक-अक्षर operands।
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
            char tmp[600];                                     /* "(" a op b ")" के लिए पर्याप्त बड़ा */
            const char *b = st[--top], *a = st[--top];
            snprintf(tmp, sizeof tmp, "(%s%c%s)", a, *p, b);
            snprintf(st[top++], 256, "%.255s", tmp);            /* a, b slots दोबारा इस्तेमाल होते हैं - अंत में copy करें */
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
