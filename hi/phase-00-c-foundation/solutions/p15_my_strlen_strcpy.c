/* प्रश्न 15: strlen और strcpy पॉइंटर शैली में लिखें (कोई इंडेक्स वेरिएबल नहीं)।
 *             strncpy जैसा safe_copy भी लिखें जो dst को कभी ओवरफ़्लो न करे।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

size_t p_strlen(const char *s)
{
    const char *p = s;
    while (*p) p++;          /* *p अंत में 0 ('\0') है -> लूप रुकता है */
    return (size_t)(p - s);  /* तय की गई दूरी = लंबाई */
}

char *p_strcpy(char *dst, const char *src)
{
    char *start = dst;
    while ((*dst++ = *src++) != '\0')
        ;                    /* कॉपी में आख़िरी '\0' भी शामिल है */
    return start;
}

/* अधिकतम cap-1 कैरेक्टर कॉपी करता है और हमेशा समाप्त करता है। कॉपी किए कैरेक्टर लौटाता है। */
size_t safe_copy(char *dst, size_t cap, const char *src)
{
    if (cap == 0) return 0;
    size_t i = 0;
    while (i < cap - 1 && src[i] != '\0') {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
    return i;
}

int main(void)
{
    assert(p_strlen("") == 0);
    assert(p_strlen("pointer") == 7);

    char buf[20];
    p_strcpy(buf, "hello");
    assert(strcmp(buf, "hello") == 0);

    char small[4];
    size_t c = safe_copy(small, sizeof small, "overflow");
    assert(c == 3 && strcmp(small, "ove") == 0);
    printf("small = \"%s\"\np15 OK\n", small);
    return 0;
}
