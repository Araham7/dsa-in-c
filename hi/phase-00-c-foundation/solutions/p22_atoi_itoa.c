/* प्रश्न 22: (a) my_atoi: "  -123" -> -123 (शुरू के स्पेस छोड़ें, वैकल्पिक चिह्न,
 *                 पहले गैर-अंक पर रुकें)।
 *             (b) my_itoa: -450 -> "-450" एक बफ़र में लिखा गया।
 *
 * atoi विचार : result = result * 10 + (c - '0')     "123": 0->1->12->123
 * itoa विचार : % 10 और / 10 से अंत से अंक लें, फिर उलटें।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

int my_atoi(const char *s)
{
    while (*s == ' ') s++;              /* स्पेस छोड़ें */
    int sign = 1;
    if (*s == '-' || *s == '+') {
        if (*s == '-') sign = -1;
        s++;
    }
    long long result = 0;               /* long long ताकि डेमो बीच में ओवरफ़्लो न हो */
    while (*s >= '0' && *s <= '9') {
        result = result * 10 + (*s - '0');
        s++;
    }
    return (int)(sign * result);
}

/* buf में कम से कम 12 कैरेक्टर की जगह होनी चाहिए (चिह्न + 10 अंक + '\0') */
void my_itoa(int value, char *buf)
{
    long long v = value;                /* long long INT_MIN को सुरक्षित रूप से सँभालता है */
    int i = 0, neg = 0;
    if (v == 0) { buf[i++] = '0'; }
    if (v < 0)  { neg = 1; v = -v; }
    while (v > 0) {
        buf[i++] = (char)('0' + v % 10);   /* आख़िरी अंक */
        v /= 10;                           /* उसे हटाएँ    */
    }
    if (neg) buf[i++] = '-';
    buf[i] = '\0';
    for (int l = 0, r = i - 1; l < r; l++, r--) {   /* अंक उलटे क्रम में निकले */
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
