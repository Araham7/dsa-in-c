/* Problem 09: KAI-DIGIT numbers aur variables ke saath infix -> postfix, output
 *             space se alag tokens.  "12 + a*(3 - b)" -> "12 a 3 b - * +"
 * Tokens ke saath shunting-yard; '^' right-associative hai.
 * Sirf numbers wale random expressions par infix (seedha recursive-descent evaluator)
 * aur bane postfix dono ko evaluate karke jaancha gaya.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <assert.h>
#include "rnd.h"

static int prec(char o) { return o == '^' ? 3 : (o == '*' || o == '/') ? 2 : 1; }

void to_postfix(const char *s, char *out)
{
    char st[256]; int top = 0;
    out[0] = '\0';
    for (const char *p = s; *p; ) {
        if (*p == ' ') { p++; continue; }
        if (isalnum((unsigned char)*p)) {
            const char *q = p;
            while (isalnum((unsigned char)*q)) q++;
            strncat(out, p, q - p); strcat(out, " ");
            p = q;
        } else if (*p == '(') { st[top++] = *p++; }
        else if (*p == ')') {
            while (st[top - 1] != '(') { char o[3] = {st[--top], ' ', 0}; strcat(out, o); }
            top--; p++;
        } else {
            char c = *p++;
            while (top && st[top - 1] != '(' && (prec(st[top - 1]) > prec(c) || (prec(st[top - 1]) == prec(c) && c != '^'))) {
                char o[3] = {st[--top], ' ', 0}; strcat(out, o);
            }
            st[top++] = c;
        }
    }
    while (top) { char o[3] = {st[--top], ' ', 0}; strcat(out, o); }
    size_t n = strlen(out);
    if (n) out[n - 1] = '\0';                         /* peeche ka space hatao */
}

/* reference: infix text ka recursive-descent evaluator (sirf numbers) */
static const char *ip;
static long long ex(void);
static void sk(void) { while (*ip == ' ') ip++; }
static long long ipow(long long b, long long e) { long long r = 1; while (e-- > 0) r *= b; return r; }
static long long prim(void) { sk(); if (*ip == '(') { ip++; long long v = ex(); sk(); ip++; return v; } long long v = 0; while (isdigit((unsigned char)*ip)) v = v * 10 + (*ip++ - '0'); return v; }
static long long pw(void) { long long b = prim(); sk(); if (*ip == '^') { ip++; return ipow(b, pw()); } return b; }   /* right assoc */
static long long term(void) { long long v = pw(); for (;;) { sk(); if (*ip == '*') { ip++; v *= pw(); } else if (*ip == '/') { ip++; long long d = pw(); v = d ? v / d : 0; } else return v; } }
static long long ex(void) { long long v = term(); for (;;) { sk(); if (*ip == '+') { ip++; v += term(); } else if (*ip == '-') { ip++; v -= term(); } else return v; } }

static long long eval_postfix(const char *s)
{
    char buf[1024]; long long st[256]; int top = 0;
    strcpy(buf, s);
    for (char *t = strtok(buf, " "); t; t = strtok(NULL, " ")) {
        if (isdigit((unsigned char)t[0])) st[top++] = atoll(t);
        else { long long b = st[--top], a = st[--top]; char o = t[0];
               st[top++] = o == '+' ? a + b : o == '-' ? a - b : o == '*' ? a * b : o == '/' ? (b ? a / b : 0) : ipow(a, b); }
    }
    return st[0];
}

static void gen(char *s, int depth)              /* random poori tarah valid infix expression */
{
    if (depth == 0 || rnd(0, 3) == 0) { char n[8]; snprintf(n, sizeof n, "%d", rnd(0, 20)); strcat(s, n); return; }
    int paren = rnd(0, 2) == 0;
    if (paren) strcat(s, "(");
    gen(s, depth - 1);
    char op[4] = {' ', "+-*/^"[rnd(0, 4)], ' ', 0};
    if (op[1] == '^') { strcat(s, " ^ "); char n[4]; snprintf(n, sizeof n, "%d", rnd(0, 3)); strcat(s, n); }   /* chhote exponents */
    else { strcat(s, op); gen(s, depth - 1); }
    if (paren) strcat(s, ")");
}

int main(void)
{
    char out[1024], s[1024];
    to_postfix("12 + a*(3 - b)", out); assert(strcmp(out, "12 a 3 b - * +") == 0);
    to_postfix("2^3^2", out);          assert(strcmp(out, "2 3 2 ^ ^") == 0);
    for (int t = 0; t < 3000; t++) {
        s[0] = '\0';
        gen(s, 4);
        to_postfix(s, out);
        ip = s;
        assert(ex() == eval_postfix(out));
    }
    printf("p09 OK\n");
    return 0;
}
