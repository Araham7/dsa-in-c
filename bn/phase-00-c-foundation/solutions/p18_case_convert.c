/* সমস্যা 18: নিজের জায়গায় to_upper, to_lower আর toggle_case।
 * মূল কথা: 'a' - 'A' == 32, তাই ASCII-তে কেস 32 পার্থক্যে
 *           (আসলে এটা বিট 5: c ^ 32 অক্ষরের কেস উল্টে দেয়)।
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
            *s ^= 32;          /* বিট 5 উল্টাও */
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
