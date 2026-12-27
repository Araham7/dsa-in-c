/* Problem 20: Check karo do lowercase strings anagram hain ya nahi.
 *             "listen" / "silent" -> haan,  "rat" / "car" -> nahi
 * Approach: 26 counters ka frequency array. a ke chars ke liye +1,
 *           b ke chars ke liye -1. Anagram <=> saare counters 0 par khatam.
 *           Letter ka index = c - 'a'.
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
    assert(!is_anagram("ab", "abb"));       /* alag lambai */
    printf("p20 OK\n");
    return 0;
}
