/* Problem 38: Reverse the words of a sentence IN PLACE, removing leading,
 *             trailing and repeated spaces.
 *   "  the sky   is  blue  " -> "blue is sky the"
 * Steps (all O(n), O(1) extra):
 *   1. compact: copy words with exactly one space between them (read/write pointers)
 *   2. reverse the whole string
 *   3. reverse each word back
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

static void rev(char *s, int l, int r) { while (l < r) { char t = s[l]; s[l++] = s[r]; s[r--] = t; } }

void reverse_words(char *s)
{
    int w = 0, r = 0, n = (int)strlen(s);
    while (r < n) {                                   /* 1. compact */
        while (r < n && s[r] == ' ') r++;             /* skip spaces */
        if (r == n) break;
        if (w > 0) s[w++] = ' ';                      /* single separator */
        while (r < n && s[r] != ' ') s[w++] = s[r++]; /* copy the word */
    }
    s[w] = '\0';
    rev(s, 0, w - 1);                                 /* 2. reverse all */
    for (int i = 0, start = 0; i <= w; i++)           /* 3. reverse each word */
        if (s[i] == ' ' || s[i] == '\0') { rev(s, start, i - 1); start = i + 1; }
}

int main(void)
{
    char a[] = "  the sky   is  blue  ", b[] = "hello", c[] = "   ", d[] = "a good   example";
    reverse_words(a); assert(strcmp(a, "blue is sky the") == 0);
    reverse_words(b); assert(strcmp(b, "hello") == 0);
    reverse_words(c); assert(strcmp(c, "") == 0);
    reverse_words(d); assert(strcmp(d, "example good a") == 0);
    printf("p38 OK\n");
    return 0;
}
