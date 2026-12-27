/* Problem 20: Check if two lowercase strings are anagrams.
 *             "listen" / "silent" -> yes,  "rat" / "car" -> no
 * Approach: frequency array of 26 counters. +1 for chars of a,
 *           -1 for chars of b. Anagram <=> all counters end at 0.
 *           Index of a letter = c - 'a'.
 * Time O(n), Space O(26) = O(1)
 */
#include <stdio.h>
#include <assert.h>

int is_anagram(const char *a, const char *b)
{
    int freq[26] = {0};
    for (; *a; a++) freq[*a - 'a']++;
    for (; *b; b++) freq[*b - 'a']--;
    for (int i = 0; i < 26; i++)
        if (freq[i] != 0) return 0;
    return 1;
}

int main(void)
{
    assert(is_anagram("listen", "silent"));
    assert(is_anagram("anagram", "nagaram"));
    assert(!is_anagram("rat", "car"));
    assert(!is_anagram("ab", "abb"));       /* different lengths */
    printf("p20 OK\n");
    return 0;
}
