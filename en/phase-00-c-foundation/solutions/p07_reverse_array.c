/* Problem 07: Reverse an array IN PLACE using two pointers (no [] at all).
 * Approach : left pointer at start, right at end; swap and move inward
 *            until they meet.
 * Time O(n), Space O(1)
 *
 *   [1 2 3 4 5]   L=1 R=5 swap -> [5 2 3 4 1]
 *                 L=2 R=4 swap -> [5 4 3 2 1]
 *                 L=R=3 stop
 */
#include <stdio.h>
#include <assert.h>

void reverse(int *arr, int n)
{
    if (n <= 1) return;
    int *left = arr;
    int *right = arr + n - 1;      /* last element */
    while (left < right) {
        int t = *left;
        *left = *right;
        *right = t;
        left++;
        right--;
    }
}

int main(void)
{
    int a[] = {1, 2, 3, 4, 5};
    reverse(a, 5);
    int expect[] = {5, 4, 3, 2, 1};
    for (int i = 0; i < 5; i++) assert(a[i] == expect[i]);

    int b[] = {7, 8};               /* even length */
    reverse(b, 2);
    assert(b[0] == 8 && b[1] == 7);

    int c[] = {42};                 /* single element */
    reverse(c, 1);
    assert(c[0] == 42);
    printf("p07 OK\n");
    return 0;
}
