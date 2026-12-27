/*
 * 04_balanced_brackets.c
 * ----------------------
 * Topic : The classic stack application - are the brackets balanced?
 *   "{[()()]}" -> yes      "([)]" -> no      "((" -> no      "())" -> no
 *
 * Every OPENING bracket is pushed. Every CLOSING bracket must match the most
 * recent unmatched opening one - exactly the top of the stack.
 *   - closing bracket and the stack is empty      -> unbalanced
 *   - closing bracket doesn't match the top       -> unbalanced
 *   - end of string and the stack is not empty    -> unbalanced
 * Returns the index of the first error (or -1 if balanced) to help users fix it.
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
            if (top == 0 || stack[top - 1] != want) return i;   /* unexpected closer */
            top--;
        }                                                       /* other characters ignored */
    }
    return top == 0 ? -1 : pos[top - 1];                        /* unclosed opener */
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
