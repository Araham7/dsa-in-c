/* प्रश्न 20: जाँचें दो छोटे अक्षरों की स्ट्रिंग एनाग्राम हैं या नहीं।
 *             "listen" / "silent" -> हाँ,  "rat" / "car" -> नहीं
 * तरीका: 26 काउंटर का फ़्रीक्वेंसी ऐरे। a के कैरेक्टर के लिए +1,
 *           b के कैरेक्टर के लिए -1। एनाग्राम <=> सभी काउंटर 0 पर ख़त्म।
 *           अक्षर का इंडेक्स = c - 'a'।
 * समय O(n), जगह O(26) = O(1)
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
    assert(!is_anagram("ab", "abb"));       /* अलग लंबाई */
    printf("p20 OK\n");
    return 0;
}
