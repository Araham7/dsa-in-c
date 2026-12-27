/* সমস্যা 35: + বা - ব্যবহার না করে দুটি পূর্ণসংখ্যা যোগ করো।
 *   a ^ b        = হাতে-রাখা উপেক্ষা করে যোগফল
 *   (a & b) << 1 = হাতে-রাখা
 *   হাতে-রাখা না থাকা পর্যন্ত বারবার করো।
 *     5 + 3:  101 ^ 011 = 110, carry (101 & 011) << 1 = 010
 *             110 ^ 010 = 100, carry 100
 *             100 ^ 100 = 000, carry 1000
 *             000 ^ 1000 = 1000 = 8, carry 0 -> শেষ
 * Unsigned গাণিতিকে করা যাতে ঋণাত্মক সংখ্যা আর wrap-around সুসংজ্ঞায়িত থাকে।
 */
#include <stdio.h>
#include <stdint.h>
#include <assert.h>

int add(int a, int b)
{
    uint32_t x = (uint32_t)a, y = (uint32_t)b;
    while (y != 0) {
        uint32_t carry = (x & y) << 1;
        x ^= y;
        y = carry;
    }
    return (int)x;
}

int negate(int a) { return add(~a, 1); }        /* two's complement */
int subtract(int a, int b) { return add(a, negate(b)); }

int main(void)
{
    assert(add(5, 3) == 8);
    assert(add(-7, 4) == -3);
    assert(add(-1, -1) == -2);
    assert(subtract(10, 25) == -15);
    for (int a = -300; a <= 300; a += 7)
        for (int b = -300; b <= 300; b += 11)
            assert(add(a, b) == a + b && subtract(a, b) == a - b);
    printf("p35 OK\n");
    return 0;
}
