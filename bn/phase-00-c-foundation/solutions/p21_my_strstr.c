/* সমস্যা 21: 'text'-এর ভেতরে 'pat'-এর প্রথম ইনডেক্স খোঁজো, নয়তো -1।
 *             text="hello world", pat="wor" -> 6
 * পদ্ধতি (সাদামাটা প্যাটার্ন মেলানো): প্রতিটি শুরুর অবস্থান i চেষ্টা করো আর
 *           ক্যারেক্টার একে একে তুলনা করো। ফেজ 3 দ্রুত KMP দেখায়।
 * সময় O(n * m) সবচেয়ে খারাপ ক্ষেত্রে
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

int find_sub(const char *text, const char *pat)
{
    int n = (int)strlen(text), m = (int)strlen(pat);
    if (m == 0) return 0;                  /* খালি প্যাটার্ন 0-তে মেলে */
    for (int i = 0; i + m <= n; i++) {     /* শেষ বৈধ শুরু n - m */
        int j = 0;
        while (j < m && text[i + j] == pat[j])
            j++;
        if (j == m) return i;              /* সব m ক্যারেক্টার মিলেছে */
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
