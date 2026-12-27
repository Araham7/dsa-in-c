/* प्रश्न 21: 'text' के अंदर 'pat' का पहला इंडेक्स खोजें, या -1।
 *             text="hello world", pat="wor" -> 6
 * तरीका (सीधा पैटर्न मिलान): हर शुरुआती स्थान i आज़माएँ और
 *           कैरेक्टर एक-एक करके तुलना करें। फ़ेज़ 3 तेज़ KMP दिखाता है।
 * समय O(n * m) सबसे बुरी स्थिति
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

int find_sub(const char *text, const char *pat)
{
    int n = (int)strlen(text), m = (int)strlen(pat);
    if (m == 0) return 0;                  /* ख़ाली पैटर्न 0 पर मेल खाता है */
    for (int i = 0; i + m <= n; i++) {     /* आख़िरी वैध शुरुआत n - m है */
        int j = 0;
        while (j < m && text[i + j] == pat[j])
            j++;
        if (j == m) return i;              /* सभी m कैरेक्टर मेल खाए */
    }
    return -1;
}

int main(void)
{
    assert(find_sub("hello world", "wor") == 6);
    assert(find_sub("aaaab", "aab") == 2);
    assert(find_sub("abc", "abcd") == -1);
    assert(find_sub("abc", "") == 0);
    assert(find_sub("abc", "x") == -1);
    printf("p21 OK\n");
    return 0;
}
