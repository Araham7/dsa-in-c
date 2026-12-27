/* Problem 03: Is an integer a palindrome? No strings allowed.
 *             121 -> yes, -121 -> no, 10 -> no.
 * Efficient approach: reverse only the SECOND HALF and compare with the first
 * half - no overflow possible.
 *   12321: x=1232 r=1 -> x=123 r=12 -> x=12 r=123 (r >= x, stop)
 *          odd length: compare x with r/10 -> 12 == 12  yes
 */
#include <stdio.h>
#include <assert.h>

int is_palindrome(int x)
{
    if (x < 0 || (x % 10 == 0 && x != 0)) return 0;   /* negatives, or trailing zero */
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
