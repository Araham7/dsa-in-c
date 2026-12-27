/* Problem 26: Har element do baar aata hai ek ko chhodkar. Use O(n) time aur
 *             O(1) space mein dhoondho.  [4,1,2,1,2] -> 4
 * Sabka XOR: jodiyan cancel (x ^ x = 0), akela bachta hai.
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
