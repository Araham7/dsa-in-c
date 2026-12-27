/*
 * 13_string_basics.c
 * ------------------
 * Topic : Everyday string techniques.
 *   - character frequency array (count[256] or count[26])
 *   - first non-repeating character
 *   - run-length encoding  "aaabccdddd" -> "a3b1c2d4"
 *   - tokenising a sentence into words (manual, and with strtok)
 *   - building strings safely with snprintf
 */

#include <stdio.h>
#include <string.h>
#include <assert.h>

int first_unique(const char *s)            /* index or -1 */
{
    int count[256] = {0};
    for (const char *p = s; *p; p++) count[(unsigned char)*p]++;
    for (int i = 0; s[i]; i++) if (count[(unsigned char)s[i]] == 1) return i;
    return -1;
}

/* writes into out (must be large enough); returns length */
int rle(const char *s, char *out, size_t cap)
{
    size_t k = 0;
    for (int i = 0; s[i]; ) {
        int j = i;
        while (s[j] == s[i]) j++;                     /* run s[i..j-1] */
        int w = snprintf(out + k, cap - k, "%c%d", s[i], j - i);
        if (w < 0 || (size_t)w >= cap - k) break;     /* would not fit */
        k += w;
        i = j;
    }
    out[k] = '\0';
    return (int)k;
}

/* manual tokeniser: prints words separated by any number of spaces */
int count_words(const char *s)
{
    int words = 0, in_word = 0;
    for (; *s; s++) {
        if (*s != ' ' && !in_word) { words++; in_word = 1; }   /* a word starts */
        else if (*s == ' ') in_word = 0;
    }
    return words;
}

int main(void)
{
    assert(first_unique("leetcode") == 0);
    assert(first_unique("loveleetcode") == 2);
    assert(first_unique("aabb") == -1);

    char out[64];
    rle("aaabccdddd", out, sizeof out);
    printf("RLE: %s\n", out);
    assert(strcmp(out, "a3b1c2d4") == 0);

    assert(count_words("  hello   world  from C ") == 4);

    /* strtok MODIFIES its input (writes '\0' over separators), so copy first */
    char line[] = "data,structures,,in,C";
    printf("tokens:");
    for (char *t = strtok(line, ","); t != NULL; t = strtok(NULL, ","))
        printf(" [%s]", t);
    printf("   (note: strtok skips the empty field)\n");
    return 0;
}
