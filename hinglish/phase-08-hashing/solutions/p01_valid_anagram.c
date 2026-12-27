/* Problem 01: Kya do strings ek doosre ke anagrams hain?
 *   (a) sirf chhote letters: count[26]
 *   (b) KOI BHI bytes (spaces, digits, capitals, UTF-8 bytes): count[256]
 *   (c) case-insensitive, spaces aur punctuation nazarandaaz ("Dormitory" vs "dirty room!")
 * Ek pass: a ke chars ke liye +1, b ke chars ke liye -1; anagram <=> saare counts 0 hain.
 * "Dono strings sort karke compare karo" se jaancha gaya.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <assert.h>
#include "rnd.h"

int anagram_lower(const char *a, const char *b)
{
    int c[26] = {0};
    for (; *a; a++) c[*a - 'a']++;
    for (; *b; b++) c[*b - 'a']--;
    for (int i = 0; i < 26; i++) if (c[i]) return 0;
    return 1;
}

int anagram_bytes(const char *a, const char *b)
{
    int c[256] = {0};
    for (; *a; a++) c[(unsigned char)*a]++;          /* cast: char signed ho sakta hai */
    for (; *b; b++) c[(unsigned char)*b]--;
    for (int i = 0; i < 256; i++) if (c[i]) return 0;
    return 1;
}

int anagram_phrase(const char *a, const char *b)
{
    int c[26] = {0};
    for (; *a; a++) if (isalpha((unsigned char)*a)) c[tolower((unsigned char)*a) - 'a']++;
    for (; *b; b++) if (isalpha((unsigned char)*b)) c[tolower((unsigned char)*b) - 'a']--;
    for (int i = 0; i < 26; i++) if (c[i]) return 0;
    return 1;
}

static int cmpc(const void *x, const void *y) { return *(const unsigned char *)x - *(const unsigned char *)y; }

int main(void)
{
    assert(anagram_lower("anagram", "nagaram") && !anagram_lower("rat", "car") && !anagram_lower("ab", "abc"));
    assert(anagram_bytes("a1 B!", "!B 1a") && !anagram_bytes("Ab", "ab"));
    assert(anagram_phrase("Dormitory", "dirty room!") && anagram_phrase("The eyes", "They see") && !anagram_phrase("abc", "abd"));
    char a[40], b[40], sa[40], sb[40];
    for (int t = 0; t < 20000; t++) {
        int n = rnd(0, 8), m = rnd(0, 1) ? n : rnd(0, 8);
        for (int i = 0; i < n; i++) a[i] = (char)('a' + rnd(0, 3));
        a[n] = '\0';
        if (rnd(0, 1)) { for (int i = 0; i < n; i++) b[i] = a[i]; for (int i = n - 1; i > 0; i--) { int j = rnd(0, i); char tmp = b[i]; b[i] = b[j]; b[j] = tmp; } b[n] = '\0'; }
        else { for (int i = 0; i < m; i++) b[i] = (char)('a' + rnd(0, 3)); b[m] = '\0'; }
        strcpy(sa, a); strcpy(sb, b);
        qsort(sa, strlen(sa), 1, cmpc); qsort(sb, strlen(sb), 1, cmpc);
        int want = strcmp(sa, sb) == 0;
        assert(anagram_lower(a, b) == want && anagram_bytes(a, b) == want);
    }
    printf("p01 OK\n");
    return 0;
}
