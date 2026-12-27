/* Problem 03: Kya integer palindrome hai? Strings allowed nahi.
 *             121 -> haan, -121 -> nahi, 10 -> nahi.
 * Kushal approach: sirf DOOSRA AADHA ulto aur pehle aadhe se compare karo
 * - koi overflow sambhav nahi.
 *   12321: x=1232 r=1 -> x=123 r=12 -> x=12 r=123 (r >= x, ruko)
 *          odd length: x ko r/10 se compare karo -> 12 == 12  haan
 */
#include <stdio.h>
#include <assert.h>

int is_palindrome(int x)
{
    if (x < 0 || (x % 10 == 0 && x != 0)) return 0;   /* negatives, ya peeche zero */
    int r = 0;
    while (x > r) {
        r = r * 10 + x % 10;
        x /= 10;
    }
    return x == r || x == r / 10;                      /* even / odd length */
}

int main(void)
{
    assert(is_palindrome(121));
    assert(is_palindrome(12321));
    assert(is_palindrome(0));
    assert(is_palindrome(1221));
    assert(!is_palindrome(-121));
    assert(!is_palindrome(10));
    assert(!is_palindrome(123));
    assert(is_palindrome(2147447412));
    printf("p03 OK\n");
    return 0;
}
