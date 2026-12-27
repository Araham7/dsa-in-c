/* Problem 22: Next lexicographic permutation, in place. If the array is the
 *             largest permutation, wrap to the smallest (sorted ascending).
 *   [1,2,3] -> [1,3,2],  [3,2,1] -> [1,2,3],  [1,1,5] -> [1,5,1]
 * Algorithm:
 *   1. find the largest i with a[i] < a[i+1]   (the "pivot"); if none, reverse all
 *   2. find the largest j > i with a[j] > a[i]; swap a[i], a[j]
 *   3. reverse a[i+1 .. end]  (it was decreasing, now becomes increasing)
 *   [1,3,5,4,2]: pivot 3 (i=1), swap with 4 -> [1,4,5,3,2], reverse tail -> [1,4,2,3,5]
 */
#include <stdio.h>
#include <assert.h>

static void reverse(int *a, int l, int r) { while (l < r) { int t = a[l]; a[l++] = a[r]; a[r--] = t; } }

int next_permutation(int *a, int n)        /* returns 0 if it wrapped around */
{
    int i = n - 2;
    while (i >= 0 && a[i] >= a[i + 1]) i--;
    if (i < 0) { reverse(a, 0, n - 1); return 0; }
    int j = n - 1;
    while (a[j] <= a[i]) j--;
    int t = a[i]; a[i] = a[j]; a[j] = t;
    reverse(a, i + 1, n - 1);
    return 1;
}

int main(void)
{
    int a[] = {1, 3, 5, 4, 2};
    next_permutation(a, 5);
    int e[] = {1, 4, 2, 3, 5};
    for (int i = 0; i < 5; i++) assert(a[i] == e[i]);

    int b[] = {3, 2, 1};
    assert(!next_permutation(b, 3) && b[0] == 1 && b[2] == 3);

    /* starting from sorted, we must visit exactly n! permutations (5! = 120) */
    int p[] = {1, 2, 3, 4, 5}, count = 1;
    while (next_permutation(p, 5)) count++;
    assert(count == 120);
    int q[] = {1, 1, 2, 2}, c2 = 1;           /* with duplicates: 4!/(2!2!) = 6 */
    while (next_permutation(q, 4)) c2++;
    assert(c2 == 6);
    printf("p22 OK\n");
    return 0;
}
