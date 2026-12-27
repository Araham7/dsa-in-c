/* प्रश्न 18: उसी जगह to_upper, to_lower और toggle_case।
 * मुख्य बात: 'a' - 'A' == 32, इसलिए ASCII में केस 32 से अलग है
 *           (असल में यह बिट 5 है: c ^ 32 अक्षर का केस पलट देता है)।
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
            *s ^= 32;          /* बिट 5 पलटें */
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
