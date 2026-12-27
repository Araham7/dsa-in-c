/* Problem 19: Sentence mein words ka kram in place ulto.
 *             "I love DSA in C"  ->  "C in DSA love I"
 *             (maano words ek-ek space se alag hain)
 *
 * Approach: 1) poori string reverse   "C ni ASD evol I"
 *           2) har word reverse       "C in DSA love I"
 * Time O(n), Space O(1)
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

static void rev(char *l, char *r)        /* [l, r] ke chars ulto */
{
    while (l < r) {
        char t = *l;
        *l++ = *r;
        *r-- = t;
    }
}

void reverse_words(char *s)
{
    size_t n = strlen(s);
    if (n == 0) return;
    rev(s, s + n - 1);                   /* kadam 1 */
    char *word = s;                      /* current word ki shuruaat */
    for (char *p = s; ; p++) {
        if (*p == ' ' || *p == '\0') {   /* word ka end */
            rev(word, p - 1);            /* kadam 2 */
            if (*p == '\0') break;
            word = p + 1;
        }
    }
}

int main(void)
{
    char s[] = "I love DSA in C";
    reverse_words(s);
    printf("%s\n", s);
    assert(strcmp(s, "C in DSA love I") == 0);

    char one[] = "single";
    reverse_words(one);
    assert(strcmp(one, "single") == 0);
    printf("p19 OK\n");
    return 0;
}
