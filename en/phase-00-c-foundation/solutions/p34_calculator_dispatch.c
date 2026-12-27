/* Problem 34: Calculator using a DISPATCH TABLE of function pointers.
 *             Given an operator char (+ - * / %), look up and call the
 *             right function. Unknown operator or division by zero -> error.
 */
#include <stdio.h>
#include <assert.h>

typedef int (*Op)(int, int, int *);     /* returns 1 ok, 0 error; result via pointer */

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
            return TABLE[i].fn(a, b, result);   /* call through the pointer */
    return 0;                                   /* unknown operator */
}

int main(void)
{
    int r;
    assert(calculate(8, '+', 2, &r) && r == 10);
    assert(calculate(8, '-', 2, &r) && r == 6);
    assert(calculate(8, '*', 2, &r) && r == 16);
    assert(calculate(8, '/', 3, &r) && r == 2);
    assert(calculate(8, '%', 3, &r) && r == 2);
    assert(!calculate(8, '/', 0, &r));          /* division by zero */
    assert(!calculate(8, '^', 2, &r));          /* unknown op */
    printf("p34 OK\n");
    return 0;
}
