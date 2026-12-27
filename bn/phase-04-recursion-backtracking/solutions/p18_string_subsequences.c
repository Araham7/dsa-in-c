/* সমস্যা 18: স্ট্রিংয়ের সব subsequence প্রিন্ট করো (ফাঁকাসহ)।
 *   "abc" -> "" a ab abc ac b bc c   (lexicographic ক্রমে যদি
 *   স্ট্রিংয়ের অক্ষর ভিন্ন ও sorted হয়, "choose next" রূপ ব্যবহার করে)
 * সাথে পুনরাবৃত্ত অক্ষরের স্ট্রিংয়ের ভিন্ন subsequence duplicate-skipping
 * নিয়মে গোনো। "aab" -> "" a aa aab ab b  = 6
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>

static int count;

void gen(const char *s, int n, int start, char *cur, int k, int print)
{
    cur[k] = '\0';
    if (print) printf("\"%s\" ", cur);
    count++;
    for (int i = start; i < n; i++) {
        if (i > start && s[i] == s[i - 1]) continue;    /* শুধু পুনরাবৃত্ত অক্ষরে গুরুত্বপূর্ণ */
        cur[k] = s[i];
        gen(s, n, i + 1, cur, k + 1, print);
    }
}

int main(void)
{
    char cur[32];
    gen("abc", 3, 0, cur, 0, 1);
    printf("\n");
    assert(count == 8);
    count = 0;
    gen("aab", 3, 0, cur, 0, 0);
    assert(count == 6);
    count = 0;
    gen("abcdefghijklmnop", 16, 0, cur, 0, 0);
    assert(count == 1 << 16);
    printf("p18 OK\n");
    return 0;
}
