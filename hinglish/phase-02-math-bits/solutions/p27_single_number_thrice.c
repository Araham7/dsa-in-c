/* Problem 27: Har element TEEN baar aata hai ek ko chhodkar (jo ek baar aata hai).
 *             [2,2,3,2] -> 3.  O(n) time, O(1) space.
 * XOR ab cancel nahi karta. Har bit position ke liye gino kitne numbers mein woh
 * set hai. 3 baar aane wale numbers 3 ke multiples dete hain, isliye
 *     jawab ka bit = (count % 3).
 * (32 * n operations. Ek mushkil "ones/twos" state machine ise ek pass mein karti hai.)
 */
#include <stdio.h>
#include <stdint.h>
#include <assert.h>

int single_thrice(const int *a, int n)
{
    uint32_t ans = 0;
    for (int b = 0; b < 32; b++) {
        int cnt = 0;
        for (int i = 0; i < n; i++) cnt += ((uint32_t)a[i] >> b) & 1;
        if (cnt % 3) ans |= 1u << b;
    }
    return (int)ans;                       /* bits ko dobara samajhne se negatives sambhal jaate hain */
}

/* one-pass version: 'ones' mein woh bits jo 1 (mod 3) baar dikhe, 'twos' mein jo 2 baar */
int single_thrice_fsm(const int *a, int n)
{
    uint32_t ones = 0, twos = 0;
    for (int i = 0; i < n; i++) {
        uint32_t x = (uint32_t)a[i];
        ones = (ones ^ x) & ~twos;
        twos = (twos ^ x) & ~ones;
    }
    return (int)ones;
}

int main(void)
{
    int a[] = {2, 2, 3, 2};
    int b[] = {0, 1, 0, 1, 0, 1, 99};
    int c[] = {-2, -2, 1, 1, -3, 1, -3, -3, -4, -2};
    assert(single_thrice(a, 4) == 3 && single_thrice_fsm(a, 4) == 3);
    assert(single_thrice(b, 7) == 99 && single_thrice_fsm(b, 7) == 99);
    assert(single_thrice(c, 10) == -4 && single_thrice_fsm(c, 10) == -4);
    printf("p27 OK\n");
    return 0;
}
