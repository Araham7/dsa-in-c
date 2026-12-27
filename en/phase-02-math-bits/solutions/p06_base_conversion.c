/* Problem 06: Convert a non-negative number to any base 2..36 (digits 0-9 then
 *             A-Z) and parse it back.
 *   255 -> base 2 "11111111", base 16 "FF", base 36 "73"
 * to_base:   repeat d = n % base, n /= base -> digits come out right-to-left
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
    do {                                   /* do-while so that n = 0 gives "0" */
        tmp[len++] = DIG[n % base];
        n /= base;
    } while (n > 0);
    for (int i = 0; i < len; i++) out[i] = tmp[len - 1 - i];   /* reverse */
    out[len] = '\0';
}

long long from_base(const char *s, int base)
{
    long long v = 0;
    for (; *s; s++) {
        const char *p = strchr(DIG, (*s >= 'a' && *s <= 'z') ? *s - 32 : *s);
        if (!p || *s == '\0') return -1;
        int d = (int)(p - DIG);
        if (d >= base) return -1;          /* invalid digit for this base */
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
    assert(from_base("12", 2) == -1);      /* '2' invalid in base 2 */
    for (int b = 2; b <= 36; b++)
        for (long long n = 0; n < 5000; n += 7) {
            to_base(n, b, buf);
            assert(from_base(buf, b) == n);
        }
    printf("p06 OK\n");
    return 0;
}
