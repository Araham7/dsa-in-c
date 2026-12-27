/* Problem 13: Remove duplicates from a SORTED array in place.
 *             Return the new length; the first 'len' elements are unique.
 *             [1 1 2 2 2 3]  ->  [1 2 3], len = 3
 *
 * Approach (two pointers / "slow-fast"):
 *   'write' marks where the next unique value goes.
 *   'read' scans every element. When a[read] differs from the last
 *   written value, copy it to a[write] and advance write.
 * Time O(n), Space O(1)
 */
#include <stdio.h>
#include <assert.h>

int remove_duplicates(int *a, int n)
{
    if (n == 0) return 0;
    int write = 1;                        /* a[0] is always kept */
    for (int read = 1; read < n; read++) {
        if (a[read] != a[write - 1])      /* new value found */
            a[write++] = a[read];
    }
    return write;
}

int main(void)
{
    int a[] = {1, 1, 2, 2, 2, 3};
    int len = remove_duplicates(a, 6);
    assert(len == 3 && a[0] == 1 && a[1] == 2 && a[2] == 3);

    int b[] = {5, 5, 5};
    assert(remove_duplicates(b, 3) == 1);

    int c[] = {1, 2, 3};
    assert(remove_duplicates(c, 3) == 3);
    printf("p13 OK\n");
    return 0;
}
