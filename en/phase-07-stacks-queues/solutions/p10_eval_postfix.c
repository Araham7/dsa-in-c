/* Problem 10: Evaluate a postfix expression of space-separated tokens with
 *             multi-digit and NEGATIVE numbers; report errors (too few operands,
 *             leftover operands, division by zero, bad token).
 * Error codes: 0 ok, 1 too few operands, 2 leftovers, 3 div by zero, 4 bad token
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <assert.h>

int eval(const char *expr, long long *out)
{
    char buf[512]; long long st[256]; int top = 0;
    strncpy(buf, expr, sizeof buf - 1); buf[sizeof buf - 1] = '\0';
    for (char *t = strtok(buf, " "); t; t = strtok(NULL, " ")) {
        char *end;
        long long v = strtoll(t, &end, 10);
        if (*end == '\0' && end != t) { st[top++] = v; continue; }      /* a whole number */
        if (strlen(t) != 1 || !strchr("+-*/", t[0])) return 4;
        if (top < 2) return 1;
        long long b = st[--top], a = st[--top];
        if (t[0] == '/' && b == 0) return 3;
        st[top++] = t[0] == '+' ? a + b : t[0] == '-' ? a - b : t[0] == '*' ? a * b : a / b;
    }
    if (top != 1) return top == 0 ? 1 : 2;
    *out = st[0];
    return 0;
}

int main(void)
{
    long long v;
    assert(eval("2 1 + 3 *", &v) == 0 && v == 9);
    assert(eval("4 13 5 / +", &v) == 0 && v == 6);
    assert(eval("-3 -4 *", &v) == 0 && v == 12);
    assert(eval("10 6 9 3 + -11 * / * 17 + 5 +", &v) == 0 && v == 22);
    assert(eval("1 +", &v) == 1 && eval("1 2", &v) == 2 && eval("1 0 /", &v) == 3 && eval("1 2 %", &v) == 4 && eval("", &v) == 1);
    printf("p10 OK\n");
    return 0;
}
