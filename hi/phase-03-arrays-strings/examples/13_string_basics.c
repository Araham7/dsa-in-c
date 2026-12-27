/*
 * 13_string_basics.c
 * ------------------
 * विषय : रोज़ की स्ट्रिंग तकनीकें।
 *   - अक्षर आवृत्ति ऐरे (count[256] या count[26])
 *   - पहला न दोहराया अक्षर
 *   - run-length encoding  "aaabccdddd" -> "a3b1c2d4"
 *   - वाक्य को शब्दों में तोड़ना (manual, और strtok से)
 *   - snprintf से स्ट्रिंग सुरक्षित तरीके से बनाना
 */

#include <stdio.h>
#include <string.h>
#include <assert.h>

int first_unique(const char *s)            /* index या -1 */
{
    int count[256] = {0};
    for (const char *p = s; *p; p++) count[(unsigned char)*p]++;
    for (int i = 0; s[i]; i++) if (count[(unsigned char)s[i]] == 1) return i;
    return -1;
}

/* out में लिखता है (पर्याप्त बड़ा होना चाहिए); लंबाई लौटाता है */
int rle(const char *s, char *out, size_t cap)
{
    size_t k = 0;
    for (int i = 0; s[i]; ) {
        int j = i;
        while (s[j] == s[i]) j++;                     /* रन s[i..j-1] */
        int w = snprintf(out + k, cap - k, "%c%d", s[i], j - i);
        if (w < 0 || (size_t)w >= cap - k) break;     /* नहीं समाएगा */
        k += w;
        i = j;
    }
    out[k] = '\0';
    return (int)k;
}

/* manual tokeniser: कितने भी spaces से अलग शब्द प्रिंट करता है */
int count_words(const char *s)
{
    int words = 0, in_word = 0;
    for (; *s; s++) {
        if (*s != ' ' && !in_word) { words++; in_word = 1; }   /* एक शब्द शुरू होता है */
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

    /* strtok अपना इनपुट बदलता है (separators पर '\0' लिखता है), इसलिए पहले कॉपी करें */
    char line[] = "data,structures,,in,C";
    printf("tokens:");
    for (char *t = strtok(line, ","); t != NULL; t = strtok(NULL, ","))
        printf(" [%s]", t);
    printf("   (note: strtok skips the empty field)\n");
    return 0;
}
