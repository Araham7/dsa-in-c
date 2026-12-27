/* Problem 18: In-place to_upper, to_lower aur toggle_case.
 * Mukhya baat: 'a' - 'A' == 32, isliye ASCII mein case 32 se alag hai
 *           (asal mein ye bit 5 hai: c ^ 32 letter ka case palat deta hai).
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

void to_upper(char *s) { for (; *s; s++) if (*s >= 'a' && *s <= 'z') *s -= 32; }
void to_lower(char *s) { for (; *s; s++) if (*s >= 'A' && *s <= 'Z') *s += 32; }

void toggle_case(char *s)
{
    for (; *s; s++)
        if ((*s >= 'a' && *s <= 'z') || (*s >= 'A' && *s <= 'Z'))
            *s ^= 32;          /* bit 5 palto */
}

int main(void)
{
    char a[] = "Hello, C 99!";
    to_upper(a);    assert(strcmp(a, "HELLO, C 99!") == 0);
    to_lower(a);    assert(strcmp(a, "hello, c 99!") == 0);
    char b[] = "DsA In c";
    toggle_case(b); assert(strcmp(b, "dSa iN C") == 0);
    printf("%s | %s\np18 OK\n", a, b);
    return 0;
}
