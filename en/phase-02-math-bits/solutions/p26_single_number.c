/* Problem 26: Every element appears twice except one. Find it in O(n) time and
 *             O(1) space.  [4,1,2,1,2] -> 4
 * XOR of everything: pairs cancel (x ^ x = 0), leaving the single one.
 */
#include <stdio.h>
#include <assert.h>

int single(const int *a, int n) { int x = 0; for (int i = 0; i < n; i++) x ^= a[i]; return x; }

int main(void)
{
    int a[] = {4, 1, 2, 1, 2};
    int b[] = {7};
    int c[] = {-3, 5, 5, 9, 9, 0, 0};
    assert(single(a, 5) == 4 && single(b, 1) == 7 && single(c, 7) == -3);
    printf("p26 OK\n");
    return 0;
}
