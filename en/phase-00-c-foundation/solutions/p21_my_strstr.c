/* Problem 21: Find the first index of 'pat' inside 'text', or -1.
 *             text="hello world", pat="wor" -> 6
 * Approach (naive pattern matching): try every start position i and
 *           compare characters one by one. Phase 3 shows the faster KMP.
 * Time O(n * m) worst case
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

int find_sub(const char *text, const char *pat)
{
    int n = (int)strlen(text), m = (int)strlen(pat);
    if (m == 0) return 0;                  /* empty pattern matches at 0 */
    for (int i = 0; i + m <= n; i++) {     /* last valid start is n - m */
        int j = 0;
        while (j < m && text[i + j] == pat[j])
            j++;
        if (j == m) return i;              /* all m chars matched */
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
