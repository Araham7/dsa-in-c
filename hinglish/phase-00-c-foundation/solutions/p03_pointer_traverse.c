/* Problem 03: Har array element ka address aur value SIRF pointer se print karo
 *             ([] indexing nahi). Phir check karo ki har address
 *             pichhle se sizeof(int) ke antar par hai.
 */
#include <stdio.h>
#include <assert.h>

int main(void)
{
    int arr[] = {11, 22, 33, 44, 55};
    int n = sizeof arr / sizeof *arr;

    int *p = arr;                         /* pehle element se shuru */
    for (int i = 0; i < n; i++, p++)      /* p++ sizeof(int) bytes khiskata hai */
        printf("element %d: address %p value %d\n", i, (void *)p, *p);

    /* lagatar addresses ke beech ka antar check karo */
    for (int *q = arr + 1; q < arr + n; q++) {
        long gap = (char *)q - (char *)(q - 1);   /* BYTES mein antar */
        assert(gap == (long)sizeof(int));
    }
    printf("every gap = %zu bytes\np03 OK\n", sizeof(int));
    return 0;
}
