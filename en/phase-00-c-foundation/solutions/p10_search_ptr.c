/* Problem 10: Linear search that returns a POINTER to the first matching
 *             element, or NULL if not found. Use it to replace the value.
 * Time O(n)
 */
#include <stdio.h>
#include <assert.h>
#include <stddef.h>

int *find(int *arr, int n, int key)
{
    for (int *p = arr; p < arr + n; p++)
        if (*p == key)
            return p;          /* address of the match */
    return NULL;               /* not found */
}

int main(void)
{
    int a[] = {4, 7, 1, 7, 9};
    int *hit = find(a, 5, 7);
    assert(hit == &a[1]);                 /* FIRST occurrence */
    printf("found 7 at index %td\n", hit - a);   /* pointer difference = index */
    *hit = 70;                            /* modify through returned pointer */
    assert(a[1] == 70 && a[3] == 7);

    assert(find(a, 5, 100) == NULL);
    printf("p10 OK\n");
    return 0;
}
