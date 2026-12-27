/*
 * 08_mutual_recursion.c
 * ---------------------
 * Topic : MUTUAL (indirect) recursion: A, B ko call karta hai aur B, A ko.
 *         C ko prototype chahiye taaki pehla function doosre ko call kar sake.
 *
 *   is_even(n) = (n == 0) ? true  : is_odd(n - 1)
 *   is_odd(n)  = (n == 0) ? false : is_even(n - 1)
 *
 * Ek zyada kaam ka udaharan: + - * / aur parentheses wale ganitiya expression ko
 * ek chhote RECURSIVE DESCENT parser se evaluate karna:
 *   expr   = term   { (+|-) term }
 *   term   = factor { (*|/) factor }
 *   factor = number | '(' expr ')'       <- factor expr ko call karta hai: mutual recursion
 */

#include <stdio.h>
#include <ctype.h>
#include <assert.h>

int is_odd(int n);                 /* prototype (aage ki ghoshna) */
int is_even(int n) { return n == 0 ? 1 : is_odd(n - 1); }
int is_odd(int n)  { return n == 0 ? 0 : is_even(n - 1); }

static const char *p;              /* expression mein current position */
long long expr(void);

static void skip(void) { while (*p == ' ') p++; }

long long factor(void)
{
    skip();
    if (*p == '(') {
        p++;                       /* '(' khao */
        long long v = expr();      /* top rule ko wapas recursive call */
        skip();
        p++;                       /* ')' khao */
        return v;
    }
    long long v = 0;
    while (isdigit((unsigned char)*p)) v = v * 10 + (*p++ - '0');
    return v;
}

long long term(void)
{
    long long v = factor();
    for (;;) {
        skip();
        if (*p == '*') { p++; v *= factor(); }
        else if (*p == '/') { p++; v /= factor(); }
        else return v;
    }
}

long long expr(void)
{
    long long v = term();
    for (;;) {
        skip();
        if (*p == '+') { p++; v += term(); }
        else if (*p == '-') { p++; v -= term(); }
        else return v;
    }
}

long long evaluate(const char *s) { p = s; return expr(); }

int main(void)
{
    assert(is_even(10) && is_odd(7) && !is_even(3));
    printf("is_even(10)=%d is_odd(7)=%d\n", is_even(10), is_odd(7));

    const char *e[] = {"2 + 3 * 4", "(2 + 3) * 4", "100 / (4 - 2) / 5", "((7))", "8 - 3 - 2"};
    long long v[] = {14, 20, 10, 7, 3};
    for (int i = 0; i < 5; i++) {
        printf("%-20s = %lld\n", e[i], evaluate(e[i]));
        assert(evaluate(e[i]) == v[i]);
    }
    return 0;
}
