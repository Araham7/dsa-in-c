/* সমস্যা 15: strlen আর strcpy পয়েন্টার ধাঁচে লেখো (কোনো ইনডেক্স ভেরিয়েবল নেই)।
 *             strncpy-এর মতো safe_copy-ও লেখো যা কখনো dst ওভারফ্লো করে না।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

size_t p_strlen(const char *s)
{
    const char *p = s;
    while (*p) p++;          /* *p শেষে 0 ('\0') -> লুপ থামে */
    return (size_t)(p - s);  /* অতিক্রান্ত দূরত্ব = দৈর্ঘ্য */
}

char *p_strcpy(char *dst, const char *src)
{
    char *start = dst;
    while ((*dst++ = *src++) != '\0')
        ;                    /* কপিতে শেষের '\0'-ও থাকে */
    return start;
}

/* সর্বোচ্চ cap-1 ক্যারেক্টার কপি করে আর সবসময় শেষ করে। কপি করা ক্যারেক্টারের সংখ্যা ফেরত দেয়। */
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
