/* Problem 02: One function returns sum, difference, product and quotient
 *             of two integers through output parameters.
 * Approach : write results through pointers. Return 0 if division by zero.
 */
#include <stdio.h>
#include <assert.h>

/* returns 1 on success, 0 if b == 0 (quotient undefined) */
int calc(int a, int b, int *sum, int *diff, int *prod, double *quot)
{
    *sum  = a + b;
    *diff = a - b;
    *prod = a * b;
    if (b == 0)
        return 0;                    /* caller must not use *quot */
    *quot = (double)a / b;           /* cast so we get real division */
    return 1;
}

int main(void)
{
    int s, d, p;
    double q;
    int ok = calc(7, 2, &s, &d, &p, &q);
    assert(ok && s == 9 && d == 5 && p == 14 && q == 3.5);
    printf("7,2 -> sum=%d diff=%d prod=%d quot=%.2f\n", s, d, p, q);

    ok = calc(5, 0, &s, &d, &p, &q);
    assert(!ok && s == 5);
    printf("5,0 -> division by zero detected\n");
    printf("p02 OK\n");
    return 0;
}
