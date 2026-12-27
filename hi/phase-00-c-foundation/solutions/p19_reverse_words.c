/* प्रश्न 19: वाक्य में शब्दों का क्रम उसी जगह उलटें।
 *             "I love DSA in C"  ->  "C in DSA love I"
 *             (मान लें शब्द एक-एक स्पेस से अलग हैं)
 *
 * तरीका: 1) पूरी स्ट्रिंग उलटें    "C ni ASD evol I"
 *           2) हर शब्द उलटें          "C in DSA love I"
 * समय O(n), जगह O(1)
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

static void rev(char *l, char *r)        /* [l, r] के कैरेक्टर उलटें */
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
    rev(s, s + n - 1);                   /* चरण 1 */
    char *word = s;                      /* वर्तमान शब्द की शुरुआत */
    for (char *p = s; ; p++) {
        if (*p == ' ' || *p == '\0') {   /* शब्द का अंत */
            rev(word, p - 1);            /* चरण 2 */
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
