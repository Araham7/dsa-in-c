/*
 * 06_pointer_arithmetic.c
 * -----------------------
 * Topic : Pointer mein n jodne se wo (n * sizeof(element)) BYTES khiskata hai, n bytes nahi.
 *
 *   int arr[4] = {10, 20, 30, 40};   (int = 4 bytes)
 *
 *   address:  1000   1004   1008   1012
 *            +------+------+------+------+
 *            |  10  |  20  |  30  |  40  |
 *            +------+------+------+------+
 *               ^      ^
 *               p     p+1   (p+1 address 1004 hai, 1001 NAHI)
 */

#include <stdio.h>
#include <stddef.h>   /* ptrdiff_t */

int main(void)
{
    int arr[4] = {10, 20, 30, 40};
    int *p = arr;                  /* array ka naam = pehle element ka address */

    for (int i = 0; i < 4; i++) {
        /* *(p + i) bilkul p[i] aur arr[i] ke barabar hai */
        printf("p+%d = %p  *(p+%d) = %d\n", i, (void *)(p + i), i, *(p + i));
    }

    /* ++ pointer ko agle element par le jaata hai */
    int *walker = arr;
    int *end    = arr + 4;         /* aakhri element ke ek aage (yahan point kar sakte ho, padh nahi sakte) */
    printf("\nWalking with a pointer: ");
    while (walker < end) {         /* same array ke pointers compare ho sakte hain */
        printf("%d ", *walker);
        walker++;
    }
    printf("\n");

    /* Do pointers ghatane se unke beech ELEMENTS ki ginti milti hai */
    int *a = &arr[3];
    int *b = &arr[0];
    ptrdiff_t gap = a - b;         /* ptrdiff_t sahi type hai; %td se print karo */
    printf("&arr[3] - &arr[0] = %td elements\n", gap);

    /* Wahi arithmetic char par 1 byte khiskata hai, double par 8 bytes */
    char   cs[2];
    double ds[2];
    printf("char  step = %td byte(s)\n", (char *)(cs + 1) - (char *)cs);
    printf("double step = %td byte(s)\n", (char *)(ds + 1) - (char *)ds);

    /* **p++ vs (*p)++ : ek classic confusion */
    int v[3] = {1, 5, 9};
    int *q = v;
    int first = *q++;   /* *q (1) padho, PHIR q ko v[1] par le jao  */
    (*q)++;             /* VALUE v[1] badhao: 5 -> 6  */
    printf("first=%d, v = {%d, %d, %d}\n", first, v[0], v[1], v[2]);
    return 0;
}
