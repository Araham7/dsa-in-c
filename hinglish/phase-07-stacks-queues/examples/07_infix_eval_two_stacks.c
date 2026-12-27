/*
 * 07_infix_eval_two_stacks.c
 * --------------------------
 * Topic : DO stacks (numbers aur operators) se INFIX expression ko seedha
 *         evaluate karo - shunting-yard + postfix evaluation milaakar.
 *
 *   "3 + 4 * (2 - 1)" = 7
 * Jab bhi shunting-yard mein koi operator output mein jaata, hum uski jagah
 * use LAGAATE hain: do numbers pop karo, result push karo.
 * Kai-digit numbers, + - * / ^, parentheses, aur unary minus support karta hai
 * (shuru mein ya '(' / doosre operator ke baad '-' ko "0 -" maana jaata hai).
 */

#include <stdio.h>
#include <ctype.h>
#include <assert.h>

static long long nums[256]; static int nt;
static char ops[256];       static int ot;

static int prec(char o) { return o == '^' ? 3 : (o == '*' || o == '/') ? 2 : 1; }

static long long ipow(long long b, long long e) { long long r = 1; while (e-- > 0) r *= b; return r; }

static void apply_top(void)
{
    char o = ops[--ot];
    long long b = nums[--nt], a = nums[--nt];
    nums[nt++] = o == '+' ? a + b : o == '-' ? a - b : o == '*' ? a * b : o == '/' ? a / b : ipow(a, b);
}

long long evaluate(const char *s)
{
    nt = ot = 0;
    int expect_operand = 1;                       /* unary minus pakadne ke liye */
    for (const char *p = s; *p; ) {
        if (*p == ' ') { p++; continue; }
        if (isdigit((unsigned char)*p)) {
            long long v = 0;
            while (isdigit((unsigned char)*p)) v = v * 10 + (*p++ - '0');
            nums[nt++] = v;
            expect_operand = 0;
        } else if (*p == '(') {
            ops[ot++] = *p++;
            expect_operand = 1;
        } else if (*p == ')') {
            while (ops[ot - 1] != '(') apply_top();
            ot--; p++;
            expect_operand = 0;
        } else {
            char o = *p++;
            if (o == '-' && expect_operand) nums[nt++] = 0;   /* unary minus: 0 - x */
            while (ot && ops[ot - 1] != '(' &&
                   (prec(ops[ot - 1]) > prec(o) || (prec(ops[ot - 1]) == prec(o) && o != '^')))
                apply_top();
            ops[ot++] = o;
            expect_operand = 1;
        }
    }
    while (ot) apply_top();
    return nums[0];
}

int main(void)
{
    struct { const char *e; long long v; } t[] = {
        {"3 + 4 * (2 - 1)", 7}, {"2 ^ 3 ^ 2", 512}, {"(1 + 2) * (3 + 4)", 21},
        {"100 / 10 / 5", 2}, {"-5 + 3", -2}, {"2 * (-3 + 10)", 14}, {"10 - 2 - 3", 5}, {"42", 42},
    };
    for (int i = 0; i < 8; i++) {
        long long r = evaluate(t[i].e);
        printf("%-20s = %lld\n", t[i].e, r);
        assert(r == t[i].v);
    }
    return 0;
}
