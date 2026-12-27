/*
 * 06_pointer_arithmetic.c
 * -----------------------
 * Topic : Adding to a pointer moves it by (n * sizeof(element)) BYTES, not n bytes.
 *
 *   int arr[4] = {10, 20, 30, 40};   (int = 4 bytes)
 *
 *   address:  1000   1004   1008   1012
 *            +------+------+------+------+
 *            |  10  |  20  |  30  |  40  |
 *            +------+------+------+------+
 *               ^      ^
 *               p     p+1   (p+1 is address 1004, NOT 1001)
 */

#include <stdio.h>
#include <stddef.h>   /* ptrdiff_t */

int main(void)
{
    int arr[4] = {10, 20, 30, 40};
    int *p = arr;                  /* array name = address of first element */

    for (int i = 0; i < 4; i++) {
        /* *(p + i) is exactly the same as p[i] and arr[i] */
        printf("p+%d = %p  *(p+%d) = %d\n", i, (void *)(p + i), i, *(p + i));
    }

    /* ++ moves the pointer to the next element */
    int *walker = arr;
    int *end    = arr + 4;         /* one past the last element (allowed to point here, not to read) */
    printf("\nWalking with a pointer: ");
    while (walker < end) {         /* pointers into the same array can be compared */
        printf("%d ", *walker);
        walker++;
    }
    printf("\n");

    /* Subtracting two pointers gives number of ELEMENTS between them */
    int *a = &arr[3];
    int *b = &arr[0];
    ptrdiff_t gap = a - b;         /* ptrdiff_t is the correct type; print with %td */
    printf("&arr[3] - &arr[0] = %td elements\n", gap);

    /* Same arithmetic on char moves 1 byte, on double 8 bytes */
    char   cs[2];
    double ds[2];
    printf("char  step = %td byte(s)\n", (char *)(cs + 1) - (char *)cs);
    printf("double step = %td byte(s)\n", (char *)(ds + 1) - (char *)ds);

    /* *p++ vs (*p)++ : a classic confusion */
    int v[3] = {1, 5, 9};
    int *q = v;
    int first = *q++;   /* read *q (1), THEN move q to v[1]  */
    (*q)++;             /* increment the VALUE v[1]: 5 -> 6  */
    printf("first=%d, v = {%d, %d, %d}\n", first, v[0], v[1], v[2]);
    return 0;
}
