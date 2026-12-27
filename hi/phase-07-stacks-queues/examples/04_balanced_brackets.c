/*
 * 04_balanced_brackets.c
 * ----------------------
 * विषय : प्रसिद्ध stack उपयोग - क्या कोष्ठक संतुलित हैं?
 *   "{[()()]}" -> हाँ      "([)]" -> नहीं      "((" -> नहीं      "())" -> नहीं
 *
 * हर खुलने वाला कोष्ठक push होता है। हर बंद होने वाले कोष्ठक को सबसे हाल के
 * बिना मेल खुलने वाले से मेल खाना चाहिए - ठीक stack का top।
 *   - बंद कोष्ठक और stack ख़ाली           -> असंतुलित
 *   - बंद कोष्ठक top से मेल नहीं          -> असंतुलित
 *   - स्ट्रिंग का अंत और stack ख़ाली नहीं   -> असंतुलित
 * उपयोगकर्ताओं को ठीक करने में मदद के लिए पहली error का index (या संतुलित हो तो -1) लौटाता है।
 */

#include <stdio.h>
#include <string.h>
#include <assert.h>

int first_error(const char *s)
{
    char stack[256];
    int pos[256], top = 0;
    for (int i = 0; s[i]; i++) {
        char c = s[i];
        if (c == '(' || c == '[' || c == '{') {
            stack[top] = c; pos[top] = i; top++;
        } else if (c == ')' || c == ']' || c == '}') {
            char want = c == ')' ? '(' : c == ']' ? '[' : '{';
            if (top == 0 || stack[top - 1] != want) return i;   /* अनपेक्षित closer */
            top--;
        }                                                       /* दूसरे अक्षर अनदेखे */
    }
    return top == 0 ? -1 : pos[top - 1];                        /* बंद न हुआ opener */
}

int main(void)
{
    const char *tests[] = {"{[()()]}", "([)]", "((", "())", "", "a*(b+c)-{d/[e]}", "}"};
    int expect[] = {-1, 2, 1, 2, -1, -1, 0};
    for (int i = 0; i < 7; i++) {
        int e = first_error(tests[i]);
        printf("%-18s %s", tests[i], e < 0 ? "balanced\n" : "ERROR at index ");
        if (e >= 0) printf("%d\n", e);
        assert(e == expect[i]);
    }
    return 0;
}
