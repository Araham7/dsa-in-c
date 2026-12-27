/* সমস্যা 22: (a) my_atoi: "  -123" -> -123 (শুরুর স্পেস বাদ, ঐচ্ছিক চিহ্ন,
 *                 প্রথম অঙ্ক-নয়-তে থামো)।
 *             (b) my_itoa: -450 -> "-450" একটি বাফারে লেখা।
 *
 * atoi ধারণা : result = result * 10 + (c - '0')     "123": 0->1->12->123
 * itoa ধারণা : % 10 আর / 10 দিয়ে শেষ থেকে অঙ্ক নাও, তারপর উল্টাও।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

int my_atoi(const char *s)
{
    while (*s == ' ') s++;              /* স্পেস বাদ দাও */
    int sign = 1;
    if (*s == '-' || *s == '+') {
        if (*s == '-') sign = -1;
        s++;
    }
    long long result = 0;               /* long long যাতে ডেমো মাঝপথে ওভারফ্লো না করে */
    while (*s >= '0' && *s <= '9') {
        result = result * 10 + (*s - '0');
        s++;
    }
    return (int)(sign * result);
}

/* buf-এ অন্তত 12টি ক্যারেক্টারের জায়গা থাকতে হবে (চিহ্ন + 10 অঙ্ক + '\0') */
void my_itoa(int value, char *buf)
{
    long long v = value;                /* long long INT_MIN নিরাপদে সামলায় */
    int i = 0, neg = 0;
    if (v == 0) { buf[i++] = '0'; }
    if (v < 0)  { neg = 1; v = -v; }
    while (v > 0) {
        buf[i++] = (char)('0' + v % 10);   /* শেষ অঙ্ক */
        v /= 10;                           /* সেটা বাদ দাও    */
    }
    if (neg) buf[i++] = '-';
    buf[i] = '\0';
    for (int l = 0, r = i - 1; l < r; l++, r--) {   /* অঙ্কগুলো উল্টো ক্রমে এসেছে */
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
