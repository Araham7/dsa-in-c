/* Problem 02: Ek function do integers ka sum, difference, product aur quotient
 *             output parameters ke through return karta hai.
 * Approach : results pointers ke through likho. Zero se division par 0 return karo.
 */
#include <stdio.h>
#include <assert.h>

/* safalta par 1, b == 0 ho to 0 return karta hai (quotient undefined) */
int calc(int a, int b, int *sum, int *diff, int *prod, double *quot)
{
    *sum  = a + b;
    *diff = a - b;
    *prod = a * b;
    if (b == 0)
        return 0;                    /* caller ko *quot use nahi karna chahiye */
    *quot = (double)a / b;           /* cast karo taaki asli division mile */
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
