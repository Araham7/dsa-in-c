/*
 * 05_pointer_basics.c
 * -------------------
 * Topic : What a pointer is: a variable that stores a memory ADDRESS.
 *
 *   int x = 42;          int *p = &x;
 *
 *   address 1000         address 2000
 *   +--------+           +--------+
 *   |   42   |  <------- |  1000  |
 *   +--------+           +--------+
 *       x                    p
 *
 *   &x  -> "address of x"         = 1000
 *   p   -> value stored in p      = 1000
 *   *p  -> "value AT address p"   = 42   (called DEREFERENCING)
 *   &p  -> address of p itself    = 2000
 */

#include <stdio.h>

int main(void)
{
    int x = 42;
    int *p = &x;              /* p is "pointer to int", initialised with address of x */

    printf("x   = %d\n", x);
    printf("&x  = %p\n", (void *)&x);    /* %p prints an address; cast to void* */
    printf("p   = %p   (same as &x)\n", (void *)p);
    printf("*p  = %d   (value at that address)\n", *p);
    printf("&p  = %p   (p has its own address)\n", (void *)&p);

    *p = 100;                 /* writing through the pointer changes x */
    printf("after *p = 100, x = %d\n", x);

    /* A pointer can be re-pointed to another variable */
    int y = 7;
    p = &y;
    printf("p now points to y, *p = %d\n", *p);

    /* NULL pointer: "points to nothing". Use it as a safe 'empty' value. */
    int *q = NULL;
    if (q == NULL)
        printf("q is NULL, so we must NOT dereference it (*q would crash)\n");

    /* Pointers to different types: the type tells the compiler how many
       bytes to read when you dereference. */
    double d = 3.14;
    double *pd = &d;
    char c = 'Z';
    char *pc = &c;
    printf("*pd = %.2f, *pc = %c\n", *pd, *pc);
    printf("sizeof(pd)=%zu sizeof(pc)=%zu  (all pointers same size on a machine)\n",
           sizeof(pd), sizeof(pc));

    return 0;
}
