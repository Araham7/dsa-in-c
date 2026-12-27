/* Problem 23: int make_range(int n, int **out) allocates an array of n ints
 *             filled with 1..n and gives it to the caller through 'out'.
 *             Return 1 on success, 0 on failure (and set *out = NULL).
 * Why int** ? The function must CHANGE the caller's pointer.
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

int make_range(int n, int **out)
{
    *out = NULL;
    if (n <= 0) return 0;
    int *arr = malloc(n * sizeof *arr);
    if (arr == NULL) return 0;
    for (int i = 0; i < n; i++)
        arr[i] = i + 1;
    *out = arr;                 /* caller's pointer now points to our block */
    return 1;
}

int main(void)
{
    int *nums = NULL;
    assert(make_range(5, &nums));
    for (int i = 0; i < 5; i++) assert(nums[i] == i + 1);
    free(nums);                 /* ownership was transferred to main */

    int *none = (int *)1;       /* any value: function must reset it to NULL */
    assert(!make_range(0, &none) && none == NULL);
    printf("p23 OK\n");
    return 0;
}
