/*
 * 06_postfix_prefix_eval.c
 * ------------------------
 * Topic : Ek stack se POSTFIX aur PREFIX expressions evaluate karna.
 *
 * POSTFIX "2 3 4 * +" (= 2 + 3*4), LEFT se RIGHT scan:
 *   number   -> push
 *   operator -> b pop, a pop, (a op b) push     <- - aur / ke liye kram maayne rakhta hai
 *   end      -> bachi akeli value jawab hai
 *     2 | 2 3 | 2 3 4 | * -> 2 12 | + -> 14
 *
 * PREFIX "+ 2 * 3 4", wahi idea ke saath RIGHT se LEFT scan, par pehla pop
 * LEFT operand hai: a pop, b pop, (a op b) push.
 * Tokens spaces se alag hain taaki kai-digit aur negative numbers chalein.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <assert.h>

static int is_number(const char *t) { return isdigit((unsigned char)t[0]) || (t[0] == '-' && isdigit((unsigned char)t[1])); }
static long long apply(long long a, char op, long long b)
{
    switch (op) { case '+': return a + b; case '-': return a - b; case '*': return a * b; default: return a / b; }
}

/* 1 aur value *out mein return karta hai, ya expression galat ho to 0 */
int eval_postfix(const char *expr, long long *out)
{
    char buf[512];
    long long st[256];
    int top = 0;
    strncpy(buf, expr, sizeof buf - 1); buf[sizeof buf - 1] = '\0';
    for (char *t = strtok(buf, " "); t; t = strtok(NULL, " ")) {
        if (is_number(t)) st[top++] = atoll(t);
        else {
            if (top < 2) return 0;               /* kaafi operands nahi */
            long long b = st[--top], a = st[--top];
            if (t[0] == '/' && b == 0) return 0; /* zero se division */
            st[top++] = apply(a, t[0], b);
        }
    }
    if (top != 1) return 0;                      /* bache operands */
    *out = st[0];
    return 1;
}

int eval_prefix(const char *expr, long long *out)
{
    char buf[512], *tok[256];
    int n = 0, top = 0;
    long long st[256];
    strncpy(buf, expr, sizeof buf - 1); buf[sizeof buf - 1] = '\0';
    for (char *t = strtok(buf, " "); t; t = strtok(NULL, " ")) tok[n++] = t;
    for (int i = n - 1; i >= 0; i--) {           /* right se left */
        if (is_number(tok[i])) st[top++] = atoll(tok[i]);
        else {
            if (top < 2) return 0;
            long long a = st[--top], b = st[--top];   /* pehla pop = LEFT operand */
            if (tok[i][0] == '/' && b == 0) return 0;
            st[top++] = apply(a, tok[i][0], b);
        }
    }
    if (top != 1) return 0;
    *out = st[0];
    return 1;
}

int main(void)
{
    long long v;
    assert(eval_postfix("2 3 4 * +", &v) && v == 14);
    assert(eval_postfix("10 2 8 * + 3 -", &v) && v == 23);
    assert(eval_postfix("100 -4 /", &v) && v == -25);
    assert(eval_postfix("7 2 -", &v) && v == 5);               /* a - b, b - a nahi */
    assert(!eval_postfix("1 +", &v) && !eval_postfix("1 2", &v) && !eval_postfix("1 0 /", &v));
    assert(eval_prefix("+ 2 * 3 4", &v) && v == 14);
    assert(eval_prefix("- 7 2", &v) && v == 5);
    assert(eval_prefix("* + 1 2 - 10 4", &v) && v == 18);      /* (1+2) * (10-4) */
    printf("postfix \"10 2 8 * + 3 -\" = 23, prefix \"* + 1 2 - 10 4\" = 18\n");
    return 0;
}
