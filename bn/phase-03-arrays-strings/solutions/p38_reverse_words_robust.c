/* সমস্যা 38: বাক্যের শব্দ IN PLACE উল্টাও, শুরুর, শেষের আর পুনরাবৃত্ত
 *             স্পেস সরিয়ে।
 *   "  the sky   is  blue  " -> "blue is sky the"
 * ধাপ (সব O(n), O(1) অতিরিক্ত):
 *   1. সংকুচিত করো: শব্দগুলো মাঝে ঠিক একটি স্পেসসহ কপি করো (read/write pointers)
 *   2. পুরো স্ট্রিং উল্টাও
 *   3. প্রতিটি শব্দ আবার উল্টাও
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

static void rev(char *s, int l, int r) { while (l < r) { char t = s[l]; s[l++] = s[r]; s[r--] = t; } }

void reverse_words(char *s)
{
    int w = 0, r = 0, n = (int)strlen(s);
    while (r < n) {                                   /* 1. সংকুচিত করো */
        while (r < n && s[r] == ' ') r++;             /* স্পেস বাদ দাও */
        if (r == n) break;
        if (w > 0) s[w++] = ' ';                      /* একক separator */
        while (r < n && s[r] != ' ') s[w++] = s[r++]; /* শব্দ কপি করো */
    }
    s[w] = '\0';
    rev(s, 0, w - 1);                                 /* 2. সব উল্টাও */
    for (int i = 0, start = 0; i <= w; i++)           /* 3. প্রতিটি শব্দ উল্টাও */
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
