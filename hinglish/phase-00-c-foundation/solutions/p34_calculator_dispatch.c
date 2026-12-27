/* Problem 34: Function pointers ki DISPATCH TABLE wala calculator.
 *             Operator char (+ - * / %) diya ho to sahi function dhoondho
 *             aur bulao. Anjaan operator ya zero se division -> error.
 */
#include <stdio.h>
#include <assert.h>

typedef int (*Op)(int, int, int *);     /* 1 theek, 0 error return karta hai; result pointer se */

static int op_add(int a, int b, int *r) { *r = a + b; return 1; }
static int op_sub(int a, int b, int *r) { *r = a - b; return 1; }
static int op_mul(int a, int b, int *r) { *r = a * b; return 1; }
static int op_div(int a, int b, int *r) { if (b == 0) return 0; *r = a / b; return 1; }
static int op_mod(int a, int b, int *r) { if (b == 0) return 0; *r = a % b; return 1; }

typedef struct { char symbol; Op fn; } Entry;

static const Entry TABLE[] = {
    {'+', op_add}, {'-', op_sub}, {'*', op_mul}, {'/', op_div}, {'%', op_mod},
};

int calculate(int a, char op, int b, int *result)
{
    int n = sizeof TABLE / sizeof TABLE[0];
    for (int i = 0; i < n; i++)
        if (TABLE[i].symbol == op)
            return TABLE[i].fn(a, b, result);   /* pointer ke through bulao */
    return 0;                                   /* anjaan operator */
}

int main(void)
{
    int r;
    assert(calculate(8, '+', 2, &r) && r == 10);
    assert(calculate(8, '-', 2, &r) && r == 6);
    assert(calculate(8, '*', 2, &r) && r == 16);
    assert(calculate(8, '/', 3, &r) && r == 2);
    assert(calculate(8, '%', 3, &r) && r == 2);
    assert(!calculate(8, '/', 0, &r));          /* zero se division */
    assert(!calculate(8, '^', 2, &r));          /* anjaan op */
    printf("p34 OK\n");
    return 0;
}
