/* Problem 03: Print the address and value of every array element using
 *             ONLY a pointer (no [] indexing). Then verify each address
 *             differs from the previous by sizeof(int).
 */
#include <stdio.h>
#include <assert.h>

int main(void)
{
    int arr[] = {11, 22, 33, 44, 55};
    int n = sizeof arr / sizeof *arr;

    int *p = arr;                         /* start at first element */
    for (int i = 0; i < n; i++, p++)      /* p++ moves sizeof(int) bytes */
        printf("element %d: address %p value %d\n", i, (void *)p, *p);

    /* verify the gap between consecutive addresses */
    for (int *q = arr + 1; q < arr + n; q++) {
        long gap = (char *)q - (char *)(q - 1);   /* gap in BYTES */
        assert(gap == (long)sizeof(int));
    }
    printf("every gap = %zu bytes\np03 OK\n", sizeof(int));
    return 0;
}
