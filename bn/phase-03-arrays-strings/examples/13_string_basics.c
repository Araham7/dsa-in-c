/*
 * 13_string_basics.c
 * ------------------
 * বিষয় : রোজকার স্ট্রিং কৌশল।
 *   - অক্ষর ফ্রিকোয়েন্সি অ্যারে (count[256] বা count[26])
 *   - প্রথম অপুনরাবৃত্ত অক্ষর
 *   - run-length encoding  "aaabccdddd" -> "a3b1c2d4"
 *   - বাক্যকে শব্দে ভাঙা (নিজে, আর strtok দিয়ে)
 *   - snprintf দিয়ে নিরাপদে স্ট্রিং বানানো
 */

#include <stdio.h>
#include <string.h>
#include <assert.h>

int first_unique(const char *s)            /* index বা -1 */
{
    int count[256] = {0};
    for (const char *p = s; *p; p++) count[(unsigned char)*p]++;
    for (int i = 0; s[i]; i++) if (count[(unsigned char)s[i]] == 1) return i;
    return -1;
}

/* out-এ লেখে (যথেষ্ট বড় হতে হবে); দৈর্ঘ্য ফেরত দেয় */
int rle(const char *s, char *out, size_t cap)
{
    size_t k = 0;
    for (int i = 0; s[i]; ) {
        int j = i;
        while (s[j] == s[i]) j++;                     /* রান s[i..j-1] */
        int w = snprintf(out + k, cap - k, "%c%d", s[i], j - i);
        if (w < 0 || (size_t)w >= cap - k) break;     /* ধরবে না */
        k += w;
        i = j;
    }
    out[k] = '\0';
    return (int)k;
}

/* নিজের tokeniser: যত স্পেসেই আলাদা হোক শব্দ প্রিন্ট করে */
int count_words(const char *s)
{
    int words = 0, in_word = 0;
    for (; *s; s++) {
        if (*s != ' ' && !in_word) { words++; in_word = 1; }   /* একটি শব্দ শুরু হয় */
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

    /* strtok তার ইনপুট বদলায় (separator-এ '\0' লেখে), তাই আগে কপি করো */
    char line[] = "data,structures,,in,C";
    printf("tokens:");
    for (char *t = strtok(line, ","); t != NULL; t = strtok(NULL, ","))
        printf(" [%s]", t);
    printf("   (note: strtok skips the empty field)\n");
    return 0;
}
