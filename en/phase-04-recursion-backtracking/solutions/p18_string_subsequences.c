/* Problem 18: Print all subsequences of a string (including the empty one).
 *   "abc" -> "" a ab abc ac b bc c   (in lexicographic order if the
 *   string's characters are distinct and sorted, using the "choose next" form)
 * Also count DISTINCT subsequences of a string with repeated letters using the
 * duplicate-skipping rule. "aab" -> "" a aa aab ab b  = 6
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
        if (i > start && s[i] == s[i - 1]) continue;    /* only matters for repeated letters */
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
