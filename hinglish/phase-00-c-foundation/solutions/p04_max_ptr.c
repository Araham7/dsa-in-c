/* Problem 04: (a) void add_n(int *x, int n) caller ke variable mein n jodta hai.
 *             (b) int *max_ptr(int *a, int *b) bade wale ka POINTER return karta hai.
 *                 Phir return hue pointer se badi value ko 0 karo.
 */
#include <stdio.h>
#include <assert.h>

void add_n(int *x, int n)
{
    *x += n;                 /* caller ka int badlo */
}

int *max_ptr(int *a, int *b)
{
    return (*a >= *b) ? a : b;   /* address return karo, value nahi */
}

int main(void)
{
    int v = 10;
    add_n(&v, 5);
    assert(v == 15);

    int p = 4, q = 9;
    int *big = max_ptr(&p, &q);  /* big q ko point karta hai */
    assert(big == &q);
    *big = 0;                    /* khud q ko badalta hai */
    assert(q == 0 && p == 4);
    printf("v=%d p=%d q=%d\np04 OK\n", v, p, q);
    return 0;
}
