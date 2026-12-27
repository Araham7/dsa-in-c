/* Problem 22: (a) my_atoi: "  -123" -> -123 (skip leading spaces, optional sign,
 *                 stop at first non-digit).
 *             (b) my_itoa: -450 -> "-450" written into a buffer.
 *
 * atoi idea : result = result * 10 + (c - '0')     "123": 0->1->12->123
 * itoa idea : take digits from the END with % 10 and / 10, then reverse.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

int my_atoi(const char *s)
{
    while (*s == ' ') s++;              /* skip spaces */
    int sign = 1;
    if (*s == '-' || *s == '+') {
        if (*s == '-') sign = -1;
        s++;
    }
    long long result = 0;               /* long long so the demo doesn't overflow mid-way */
    while (*s >= '0' && *s <= '9') {
        result = result * 10 + (*s - '0');
        s++;
    }
    return (int)(sign * result);
}

/* buf must have room for at least 12 chars (sign + 10 digits + '\0') */
void my_itoa(int value, char *buf)
{
    long long v = value;                /* long long handles INT_MIN safely */
    int i = 0, neg = 0;
    if (v == 0) { buf[i++] = '0'; }
    if (v < 0)  { neg = 1; v = -v; }
    while (v > 0) {
        buf[i++] = (char)('0' + v % 10);   /* last digit */
        v /= 10;                           /* drop it    */
    }
    if (neg) buf[i++] = '-';
    buf[i] = '\0';
    for (int l = 0, r = i - 1; l < r; l++, r--) {   /* digits came out reversed */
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
