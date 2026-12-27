/* Problem 10: Linear search jo pehle milte element ka POINTER return kare,
 *             ya na mile to NULL. Isse value replace karo.
 * Time O(n)
 */
#include <stdio.h>
#include <assert.h>
#include <stddef.h>

int *find(int *arr, int n, int key)
{
    for (int *p = arr; p < arr + n; p++)
        if (*p == key)
            return p;          /* match ka address */
    return NULL;               /* nahi mila */
}

int main(void)
{
    int a[] = {4, 7, 1, 7, 9};
    int *hit = find(a, 5, 7);
    assert(hit == &a[1]);                 /* PEHLI baar aana */
    printf("found 7 at index %td\n", hit - a);   /* pointer ka antar = index */
    *hit = 70;                            /* return hue pointer se badlo */
    assert(a[1] == 70 && a[3] == 7);

    assert(find(a, 5, 100) == NULL);
    printf("p10 OK\n");
    return 0;
}
