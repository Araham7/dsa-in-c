/* उदाहरण 01: Direct-address table - "perfect" hash table।
 *
 * अगर keys छोटे पूर्णांक हैं (0..K-1), तो key ही index है:
 *     table[key] = value         O(1), कोई collisions नहीं, कोई hash function नहीं।
 * असल ज़िंदगी: board पर लटकी होटल कमरे की चाबियाँ जहाँ hook नंबर = कमरा नंबर।
 *
 * यहाँ दिखाया गया:
 *   1. count ऐरे से एक कक्षा के अंक (0..100) गिनना
 *   2. छोटे अक्षरों के लिए "seen" table - पहला दोहराया अक्षर
 *   3. जब keys बड़ी हों तो यह काम करना क्यों बंद करता है (phone numbers, strings)
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

int main(void)
{
    /* 1. अंकों का histogram: key = अंक (0..100), value = कितने छात्रों को मिला */
    int marks[] = {72, 85, 72, 90, 85, 72, 100, 0, 55};
    int n = sizeof marks / sizeof marks[0];
    int count[101] = {0};                     /* हर संभव key के लिए एक slot */
    for (int i = 0; i < n; i++) count[marks[i]]++;
    printf("students with 72: %d, with 85: %d, with 99: %d\n", count[72], count[85], count[99]);
    assert(count[72] == 3 && count[85] == 2 && count[99] == 0);

    /* 2. पहला दोहराया अक्षर - table याद रखता है हमने क्या देखा */
    const char *s = "programming";
    int seen[26] = {0};
    char first = 0;
    for (const char *p = s; *p; p++) {
        if (seen[*p - 'a']) { first = *p; break; }
        seen[*p - 'a'] = 1;
    }
    printf("first repeated letter in \"%s\": %c\n", s, first);
    assert(first == 'r');

    /* 3. सीमा: भारतीय mobile नंबर में 10 अंक हैं -> 10^10 संभव keys।
     *    Ints के direct table को 40 GB चाहिए, भले ही हम सिर्फ़ 100 contacts रखें।
     *    इसीलिए हमें HASHING चाहिए: बड़े key space को छोटे table में दबाएँ। */
    printf("direct table for 10-digit phone numbers would need %.0f GB of ints\n", 1e10 * sizeof(int) / 1e9);
    return 0;
}
