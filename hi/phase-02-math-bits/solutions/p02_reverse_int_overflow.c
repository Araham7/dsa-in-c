/* प्रश्न 02: 32-bit int के अंक उलटें। अगर परिणाम int में न समाए
 *             तो 0 लौटाएँ। चिह्न रखें: -123 -> -321, 120 -> 21।
 * तरीका: r = r*10 + d, पर उससे पहले जाँचें कि r int सीमा से बाहर न जाए:
 *   if r > INT_MAX/10  (or r == INT_MAX/10 and d > 7) -> overflow
 *   if r < INT_MIN/10  (or r == INT_MIN/10 and d < -8) -> overflow
 * ऋणात्मक n के साथ सीधा काम: C में ऋणात्मक n के लिए n % 10 ऋणात्मक है।
 */
#include <stdio.h>
#include <limits.h>
#include <assert.h>

int reverse_int(int n)
{
    int r = 0;
    while (n != 0) {
        int d = n % 10;                           /* n = -123 के लिए -3 */
        n /= 10;
        if (r > INT_MAX / 10 || (r == INT_MAX / 10 && d > 7)) return 0;
        if (r < INT_MIN / 10 || (r == INT_MIN / 10 && d < -8)) return 0;
        r = r * 10 + d;
    }
    return r;
}

int main(void)
{
    assert(reverse_int(123) == 321);
    assert(reverse_int(-123) == -321);
    assert(reverse_int(120) == 21);
    assert(reverse_int(0) == 0);
    assert(reverse_int(1534236469) == 0);         /* 9646324351 ओवरफ़्लो करता है */
    assert(reverse_int(-2147483648) == 0);
    assert(reverse_int(1463847412) == 2147483641);/* ठीक समाता है */
    printf("p02 OK\n");
    return 0;
}
