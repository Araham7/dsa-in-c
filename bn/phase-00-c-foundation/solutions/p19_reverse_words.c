/* সমস্যা 19: বাক্যে শব্দের ক্রম নিজের জায়গায় উল্টাও।
 *             "I love DSA in C"  ->  "C in DSA love I"
 *             (ধরো শব্দগুলো একটি করে স্পেসে আলাদা)
 *
 * পদ্ধতি: 1) পুরো স্ট্রিং উল্টাও   "C ni ASD evol I"
 *           2) প্রতিটি শব্দ উল্টাও    "C in DSA love I"
 * সময় O(n), জায়গা O(1)
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

static void rev(char *l, char *r)        /* [l, r]-এর ক্যারেক্টার উল্টাও */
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
    rev(s, s + n - 1);                   /* ধাপ 1 */
    char *word = s;                      /* বর্তমান শব্দের শুরু */
    for (char *p = s; ; p++) {
        if (*p == ' ' || *p == '\0') {   /* শব্দের শেষ */
            rev(word, p - 1);            /* ধাপ 2 */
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
