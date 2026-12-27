/* Problem 19: Reverse the order of words in a sentence, in place.
 *             "I love DSA in C"  ->  "C in DSA love I"
 *             (assume words are separated by single spaces)
 *
 * Approach: 1) reverse the whole string   "C ni ASD evol I"
 *           2) reverse each word         "C in DSA love I"
 * Time O(n), Space O(1)
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

static void rev(char *l, char *r)        /* reverse chars in [l, r] */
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
    rev(s, s + n - 1);                   /* step 1 */
    char *word = s;                      /* start of current word */
    for (char *p = s; ; p++) {
        if (*p == ' ' || *p == '\0') {   /* end of a word */
            rev(word, p - 1);            /* step 2 */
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
