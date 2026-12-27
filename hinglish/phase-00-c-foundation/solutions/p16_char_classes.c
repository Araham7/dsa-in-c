/* Problem 16: String mein vowels, consonants, digits, spaces aur baaki gino.
 *             ctype.h ke BINA, ASCII ranges se likha gaya.
 */
#include <stdio.h>
#include <assert.h>

typedef struct { int vowels, consonants, digits, spaces, others; } Counts;

static int is_letter(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }
static char to_lower(char c) { return (c >= 'A' && c <= 'Z') ? (char)(c + 32) : c; }

Counts classify(const char *s)
{
    Counts k = {0, 0, 0, 0, 0};
    for (; *s; s++) {
        char c = to_lower(*s);
        if (is_letter(c)) {
            if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') k.vowels++;
            else k.consonants++;
        } else if (c >= '0' && c <= '9') k.digits++;
        else if (c == ' ') k.spaces++;
        else k.others++;
    }
    return k;   /* chhota struct by value return karna theek hai */
}

int main(void)
{
    Counts k = classify("Hello World 2026!");
    printf("v=%d c=%d d=%d s=%d o=%d\n", k.vowels, k.consonants, k.digits, k.spaces, k.others);
    assert(k.vowels == 3 && k.consonants == 7 && k.digits == 4 && k.spaces == 2 && k.others == 1);
    printf("p16 OK\n");
    return 0;
}
