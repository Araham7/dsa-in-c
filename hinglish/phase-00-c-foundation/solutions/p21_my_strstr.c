/* Problem 21: 'text' ke andar 'pat' ka pehla index dhoondho, ya -1.
 *             text="hello world", pat="wor" -> 6
 * Approach (naive pattern matching): har start position i try karo aur
 *           characters ek-ek karke compare karo. Phase 3 tez KMP dikhata hai.
 * Time O(n * m) worst case
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

int find_sub(const char *text, const char *pat)
{
    int n = (int)strlen(text), m = (int)strlen(pat);
    if (m == 0) return 0;                  /* khaali pattern 0 par match karta hai */
    for (int i = 0; i + m <= n; i++) {     /* aakhri valid start n - m hai */
        int j = 0;
        while (j < m && text[i + j] == pat[j])
            j++;
        if (j == m) return i;              /* saare m chars match hue */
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
