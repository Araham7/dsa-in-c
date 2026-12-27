/* प्रश्न 06: अऋणात्मक संख्या को किसी भी आधार 2..36 में बदलें (अंक 0-9 फिर
 *             A-Z) और वापस पार्स करें।
 *   255 -> base 2 "11111111", base 16 "FF", base 36 "73"
 * to_base:   d = n % base, n /= base दोहराएँ -> अंक दाएँ-से-बाएँ निकलते हैं
 * from_base: v = v * base + digit
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

static const char DIG[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";

void to_base(unsigned long long n, int base, char *out)
{
    char tmp[70];
    int len = 0;
    do {                                   /* do-while ताकि n = 0 से "0" मिले */
        tmp[len++] = DIG[n % base];
        n /= base;
    } while (n > 0);
    for (int i = 0; i < len; i++) out[i] = tmp[len - 1 - i];   /* उलटा */
    out[len] = '\0';
}

long long from_base(const char *s, int base)
{
    long long v = 0;
    for (; *s; s++) {
        const char *p = strchr(DIG, (*s >= 'a' && *s <= 'z') ? *s - 32 : *s);
        if (!p || *s == '\0') return -1;
        int d = (int)(p - DIG);
        if (d >= base) return -1;          /* इस आधार के लिए अमान्य अंक */
        v = v * base + d;
    }
    return v;
}

int main(void)
{
    char buf[70];
    to_base(255, 2, buf);  assert(strcmp(buf, "11111111") == 0);
    to_base(255, 16, buf); assert(strcmp(buf, "FF") == 0);
    to_base(255, 36, buf); assert(strcmp(buf, "73") == 0);
    to_base(0, 7, buf);    assert(strcmp(buf, "0") == 0);
    assert(from_base("ff", 16) == 255);
    assert(from_base("12", 2) == -1);      /* आधार 2 में '2' अमान्य */
    for (int b = 2; b <= 36; b++)
        for (long long n = 0; n < 5000; n += 7) {
            to_base(n, b, buf);
            assert(from_base(buf, b) == n);
        }
    printf("p06 OK\n");
    return 0;
}
