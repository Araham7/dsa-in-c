/* Problem 23: int make_range(int n, int **out) n ints ka array allocate karta hai
 *             jo 1..n se bhara ho aur use 'out' ke through caller ko deta hai.
 *             Safalta par 1, failure par 0 return karo (aur *out = NULL set karo).
 * int** kyun? Function ko caller ka pointer BADALNA hai.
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
    *out = arr;                 /* caller ka pointer ab hamare block ko point karta hai */
    return 1;
}

int main(void)
{
    int *nums = NULL;
    assert(make_range(5, &nums));
    for (int i = 0; i < 5; i++) assert(nums[i] == i + 1);
    free(nums);                 /* ownership main ko de di gayi */

    int *none = (int *)1;       /* koi bhi value: function ko ise NULL karna hoga */
    assert(!make_range(0, &none) && none == NULL);
    printf("p23 OK\n");
    return 0;
}
