/* Problem 28: Har element do baar aata hai sivaay DO elements a aur b ke.
 *             Dono ko O(n) time, O(1) space mein dhoondho.  [1,2,1,3,2,5] -> 3, 5
 * 1. x = sabka XOR = a ^ b (non-zero kyunki a != b).
 * 2. x ka koi bhi set bit lo, jaise sabse neeche wala: bit = x & -x. Wahan a aur b alag hain.
 * 3. Us bit ke hisaab se numbers ko do groups mein baanto; har group ka XOR lo.
 *    Jodiyan ek hi group mein jaati hain aur cancel; a aur b alag groups mein.
 */
#include <stdio.h>
#include <stdint.h>
#include <assert.h>

void two_unique(const int *arr, int n, int *a, int *b)
{
    uint32_t x = 0;
    for (int i = 0; i < n; i++) x ^= (uint32_t)arr[i];
    uint32_t bit = x & (~x + 1);                /* sabse neeche ka set bit (unsigned -x) */
    uint32_t g1 = 0, g2 = 0;
    for (int i = 0; i < n; i++) {
        if ((uint32_t)arr[i] & bit) g1 ^= (uint32_t)arr[i];
        else                        g2 ^= (uint32_t)arr[i];
    }
    *a = (int)(g1 < g2 ? g1 : g2);              /* testing ke liye fixed kram mein return */
    *b = (int)(g1 < g2 ? g2 : g1);
}

int main(void)
{
    int arr[] = {1, 2, 1, 3, 2, 5}, a, b;
    two_unique(arr, 6, &a, &b);
    assert(a == 3 && b == 5);
    int arr2[] = {0, 7, 9, 9};
    two_unique(arr2, 4, &a, &b);
    assert(a == 0 && b == 7);
    printf("p28 OK\n");
    return 0;
}
