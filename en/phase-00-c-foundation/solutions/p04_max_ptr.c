/* Problem 04: (a) void add_n(int *x, int n) adds n to the caller's variable.
 *             (b) int *max_ptr(int *a, int *b) returns a POINTER to the larger.
 *                 Then use the returned pointer to set the larger value to 0.
 */
#include <stdio.h>
#include <assert.h>

void add_n(int *x, int n)
{
    *x += n;                 /* modify the caller's int */
}

int *max_ptr(int *a, int *b)
{
    return (*a >= *b) ? a : b;   /* return the address, not the value */
}

int main(void)
{
    int v = 10;
    add_n(&v, 5);
    assert(v == 15);

    int p = 4, q = 9;
    int *big = max_ptr(&p, &q);  /* big points to q */
    assert(big == &q);
    *big = 0;                    /* changes q itself */
    assert(q == 0 && p == 4);
    printf("v=%d p=%d q=%d\np04 OK\n", v, p, q);
    return 0;
}
