/* प्रश्न 38: वाक्य के शब्द IN PLACE उलटें, शुरुआती, अंतिम और दोहराए
 *             spaces हटाते हुए।
 *   "  the sky   is  blue  " -> "blue is sky the"
 * चरण (सभी O(n), O(1) अतिरिक्त):
 *   1. सिकोड़ें: शब्दों को बीच में ठीक एक space के साथ कॉपी करें (read/write pointers)
 *   2. पूरी स्ट्रिंग उलटें
 *   3. हर शब्द को वापस उलटें
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

static void rev(char *s, int l, int r) { while (l < r) { char t = s[l]; s[l++] = s[r]; s[r--] = t; } }

void reverse_words(char *s)
{
    int w = 0, r = 0, n = (int)strlen(s);
    while (r < n) {                                   /* 1. सिकोड़ें */
        while (r < n && s[r] == ' ') r++;             /* स्पेस छोड़ें */
        if (r == n) break;
        if (w > 0) s[w++] = ' ';                      /* अकेला separator */
        while (r < n && s[r] != ' ') s[w++] = s[r++]; /* शब्द कॉपी करें */
    }
    s[w] = '\0';
    rev(s, 0, w - 1);                                 /* 2. सब उलटें */
    for (int i = 0, start = 0; i <= w; i++)           /* 3. हर शब्द उलटें */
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
