/* Problem 25: Kya n 2 ki power hai? 4 ki? 3 ki? (2 aur 4 ke liye loop nahi)
 *   2: n > 0 && (n & (n-1)) == 0
 *   4: 2 ki power AUR bit even position par: (n & 0x55555555) != 0
 *      (vikalp: 2 ki power aur n % 3 == 1)
 *   3: koi bit trick nahi - 32 bits mein 3 ki sabse badi power 3^19 = 1162261467;
 *      n 3 ki power hai agar aur sirf agar n > 0 aur 1162261467 % n == 0 (3 prime hai).
 */
#include <stdio.h>
#include <stdint.h>
#include <assert.h>

int pow2(int64_t n) { return n > 0 && (n & (n - 1)) == 0; }
int pow4(int64_t n) { return pow2(n) && (n & 0x5555555555555555LL) != 0; }
int pow3(int64_t n) { return n > 0 && n <= 1162261467 && 1162261467 % n == 0; }

int main(void)
{
    int c2 = 0, c4 = 0, c3 = 0;
    for (int64_t n = -10; n <= (1LL << 31); n += (n < 100000 ? 1 : 997)) {
        c2 += pow2(n); c4 += pow4(n); c3 += pow3(n);
    }
    for (int k = 0; k < 31; k++) {
        assert(pow2(1LL << k));
        assert(pow4(1LL << k) == (k % 2 == 0));
    }
    int64_t p = 1;
    for (int k = 0; k <= 19; k++, p *= 3) assert(pow3(p));
    assert(!pow2(0) && !pow2(6) && !pow4(8) && pow4(64) && !pow3(45) && pow3(81));
    printf("p25 OK\n");
    return 0;
}
