/* Problem 27: Every element appears THREE times except one (which appears once).
 *             [2,2,3,2] -> 3.  O(n) time, O(1) space.
 * XOR no longer cancels. Count, for each bit position, how many numbers have it
 * set. Numbers appearing 3 times contribute multiples of 3, so
 *     bit of answer = (count % 3).
 * (32 * n operations. A trickier "ones/twos" state machine does it in one pass.)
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
    return (int)ans;                       /* reinterpreting bits handles negatives */
}

/* one-pass version: 'ones' holds bits seen 1 (mod 3) times, 'twos' bits seen 2 times */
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
