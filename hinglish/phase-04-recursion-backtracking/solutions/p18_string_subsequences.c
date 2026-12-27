/* Problem 18: String ke saare subsequences print karo (khaali samet).
 *   "abc" -> "" a ab abc ac b bc c   (lexicographic kram mein agar
 *   string ke characters alag aur sorted hon, "choose next" roop use karke)
 * Saath hi dohraaye letters wali string ke ALAG subsequences duplicate-skipping
 * niyam se gino. "aab" -> "" a aa aab ab b  = 6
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
        if (i > start && s[i] == s[i - 1]) continue;    /* sirf dohraaye letters ke liye maayne rakhta hai */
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
