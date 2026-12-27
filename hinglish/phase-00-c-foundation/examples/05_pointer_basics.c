/*
 * 05_pointer_basics.c
 * -------------------
 * Topic : Pointer kya hai: ek variable jo memory ADDRESS rakhta hai.
 *
 *   int x = 42;          int *p = &x;
 *
 *   address 1000         address 2000
 *   +--------+           +--------+
 *   |   42   |  <------- |  1000  |
 *   +--------+           +--------+
 *       x                    p
 *
 *   &x  -> "x ka address"            = 1000
 *   p   -> p mein rakhi value        = 1000
 *   *p  -> "address p PAR value"     = 42   (ise DEREFERENCING kehte hain)
 *   &p  -> khud p ka address        = 2000
 */

#include <stdio.h>

int main(void)
{
    int x = 42;
    int *p = &x;              /* p "int ka pointer" hai, x ke address se initialise kiya */

    printf("x   = %d\n", x);
    printf("&x  = %p\n", (void *)&x);    /* %p address print karta hai; void* mein cast karo */
    printf("p   = %p   (same as &x)\n", (void *)p);
    printf("*p  = %d   (value at that address)\n", *p);
    printf("&p  = %p   (p has its own address)\n", (void *)&p);

    *p = 100;                 /* pointer ke through likhne se x badalta hai */
    printf("after *p = 100, x = %d\n", x);

    /* Pointer ko kisi doosre variable ki taraf mod sakte hain */
    int y = 7;
    p = &y;
    printf("p now points to y, *p = %d\n", *p);

    /* NULL pointer: "kisi cheez ko point nahi karta". Ise safe 'khaali' value ki tarah use karo. */
    int *q = NULL;
    if (q == NULL)
        printf("q is NULL, so we must NOT dereference it (*q would crash)\n");

    /* Alag types ke pointers: type compiler ko batata hai ki dereference karte waqt
       kitne bytes padhne hain. */
    double d = 3.14;
    double *pd = &d;
    char c = 'Z';
    char *pc = &c;
    printf("*pd = %.2f, *pc = %c\n", *pd, *pc);
    printf("sizeof(pd)=%zu sizeof(pc)=%zu  (all pointers same size on a machine)\n",
           sizeof(pd), sizeof(pc));

    return 0;
}
