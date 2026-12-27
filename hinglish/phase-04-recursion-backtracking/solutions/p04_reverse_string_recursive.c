/* Problem 04: String ko recursively in place ulto (do-sira), aur saath hi
 *             recursively check karo ki woh non-letters ko nazarandaaz karke palindrome hai.
 */
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <assert.h>

void rev(char *s, int lo, int hi)
{
    if (lo >= hi) return;
    char t = s[lo]; s[lo] = s[hi]; s[hi] = t;
    rev(s, lo + 1, hi - 1);
}

int pal(const char *s, int lo, int hi)
{
    if (lo >= hi) return 1;
    if (!isalpha((unsigned char)s[lo])) return pal(s, lo + 1, hi);    /* kachra chhodo */
    if (!isalpha((unsigned char)s[hi])) return pal(s, lo, hi - 1);
    if (tolower((unsigned char)s[lo]) != tolower((unsigned char)s[hi])) return 0;
    return pal(s, lo + 1, hi - 1);
}

int main(void)
{
    char a[] = "recursion", b[] = "", c[] = "x";
    rev(a, 0, (int)strlen(a) - 1); assert(strcmp(a, "noisrucer") == 0);
    rev(b, 0, -1);                 assert(strcmp(b, "") == 0);
    rev(c, 0, 0);                  assert(strcmp(c, "x") == 0);
    const char *p = "Was it a car or a cat I saw?";
    assert(pal(p, 0, (int)strlen(p) - 1));
    assert(!pal("hello", 0, 4));
    printf("p04 OK\n");
    return 0;
}
