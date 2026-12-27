/* प्रश्न 03: क्या पूर्णांक पैलिंड्रोम है? स्ट्रिंग की अनुमति नहीं।
 *             121 -> हाँ, -121 -> नहीं, 10 -> नहीं।
 * कुशल तरीका: सिर्फ़ दूसरा आधा उलटें और पहले आधे से तुलना करें
 * - कोई ओवरफ़्लो संभव नहीं।
 *   12321: x=1232 r=1 -> x=123 r=12 -> x=12 r=123 (r >= x, रुकें)
 *          विषम लंबाई: x की r/10 से तुलना करें -> 12 == 12  हाँ
 */
#include <stdio.h>
#include <assert.h>

int is_palindrome(int x)
{
    if (x < 0 || (x % 10 == 0 && x != 0)) return 0;   /* ऋणात्मक, या पीछे शून्य */
    int r = 0;
    while (x > r) {
        r = r * 10 + x % 10;
        x /= 10;
    }
    return x == r || x == r / 10;                      /* सम / विषम लंबाई */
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
