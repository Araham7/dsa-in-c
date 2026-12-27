/* Problem 22: (a) my_atoi: "  -123" -> -123 (shuru ke spaces chhodo, optional sign,
 *                 pehle non-digit par ruko).
 *             (b) my_itoa: -450 -> "-450" ek buffer mein likha gaya.
 *
 * atoi idea : result = result * 10 + (c - '0')     "123": 0->1->12->123
 * itoa idea : % 10 aur / 10 se END se digits lo, phir reverse karo.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

int my_atoi(const char *s)
{
    while (*s == ' ') s++;              /* spaces chhodo */
    int sign = 1;
    if (*s == '-' || *s == '+') {
        if (*s == '-') sign = -1;
        s++;
    }
    long long result = 0;               /* long long taaki demo beech mein overflow na ho */
    while (*s >= '0' && *s <= '9') {
        result = result * 10 + (*s - '0');
        s++;
    }
    return (int)(sign * result);
}

/* buf mein kam se kam 12 chars ki jagah honi chahiye (sign + 10 digits + '\0') */
void my_itoa(int value, char *buf)
{
    long long v = value;                /* long long INT_MIN ko safely sambhalta hai */
    int i = 0, neg = 0;
    if (v == 0) { buf[i++] = '0'; }
    if (v < 0)  { neg = 1; v = -v; }
    while (v > 0) {
        buf[i++] = (char)('0' + v % 10);   /* aakhri digit */
        v /= 10;                           /* use hatao    */
    }
    if (neg) buf[i++] = '-';
    buf[i] = '\0';
    for (int l = 0, r = i - 1; l < r; l++, r--) {   /* digits ulte kram mein nikle */
        char t = buf[l]; buf[l] = buf[r]; buf[r] = t;
    }
}

int main(void)
{
    assert(my_atoi("123") == 123);
    assert(my_atoi("   -42abc") == -42);
    assert(my_atoi("+7") == 7);
    assert(my_atoi("abc") == 0);

    char buf[16];
    my_itoa(-450, buf);       assert(strcmp(buf, "-450") == 0);
    my_itoa(0, buf);          assert(strcmp(buf, "0") == 0);
    my_itoa(2147483647, buf); assert(strcmp(buf, "2147483647") == 0);
    my_itoa(-2147483647 - 1, buf); assert(strcmp(buf, "-2147483648") == 0);
    printf("p22 OK\n");
    return 0;
}
