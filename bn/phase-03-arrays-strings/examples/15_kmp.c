/*
 * 15_kmp.c
 * --------
 * বিষয় : O(n + m)-এ Knuth-Morris-Pratt (KMP) pattern matching।
 *
 * সরল matcher mismatch-এর পর গোড়া থেকে আবার চলে: সবচেয়ে খারাপ O(n*m)
 * (টেক্সট "aaaa...ab", pattern "aaab")। KMP টেক্সটে কখনো পেছোয় না।
 *
 * PREFIX FUNCTION (failure function):
 *   pi[i] = p[0..i]-এর দীর্ঘতম প্রকৃত prefix যা p[0..i]-এর
 *           suffix-ও, তার দৈর্ঘ্য।
 *
 *   p   =  a  b  a  b  a  c  a
 *   pi  =  0  0  1  2  3  0  1
 *   যেমন p[0..4] = "ababa": prefix "aba" == suffix "aba" -> pi[4] = 3
 *
 * j-টি অক্ষর মেলানোর পর mismatch হলে আমরা জানি টেক্সট
 * p[0..j-1]-এ শেষ, তাই এমনভাবে এগোতে পারি যেন pi[j-1] অক্ষর মিলেছে -
 * টেক্সট আবার পড়ার দরকার নেই।
 *
 * কৌশল: prefix function-কে  pattern + '#' + text-এ চালালে প্রতিটি
 * অবস্থান পাওয়া যায় যেখানে pi == m: সেগুলোই মিল।
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

void prefix_function(const char *p, int m, int *pi)
{
    pi[0] = 0;
    int k = 0;                                /* বর্তমান মেলা prefix-এর দৈর্ঘ্য */
    for (int i = 1; i < m; i++) {
        while (k > 0 && p[i] != p[k]) k = pi[k - 1];   /* পিছিয়ে যাও */
        if (p[i] == p[k]) k++;
        pi[i] = k;
    }
}

/* t-এ p-এর সব উপস্থিতি প্রিন্ট ও গণনা করে */
int kmp_search(const char *t, const char *p, int *positions)
{
    int n = (int)strlen(t), m = (int)strlen(p), count = 0;
    if (m == 0) return 0;
    int *pi = malloc(m * sizeof *pi);
    if (!pi) return -1;
    prefix_function(p, m, pi);
    int j = 0;                                /* এ পর্যন্ত মেলা p-এর অক্ষর */
    for (int i = 0; i < n; i++) {
        while (j > 0 && t[i] != p[j]) j = pi[j - 1];   /* mismatch: pattern সরাও */
        if (t[i] == p[j]) j++;
        if (j == m) {                         /* i-তে শেষ পূর্ণ মিল */
            positions[count++] = i - m + 1;
            j = pi[j - 1];                    /* চালিয়ে যাও: মিল overlap করতে পারে */
        }
    }
    free(pi);
    return count;
}

int main(void)
{
    const char *p = "ababaca";
    int pi[7];
    prefix_function(p, 7, pi);
    printf("pattern : a b a b a c a\npi      :");
    for (int i = 0; i < 7; i++) printf(" %d", pi[i]);
    printf("\n");
    int e[] = {0, 0, 1, 2, 3, 0, 1};
    for (int i = 0; i < 7; i++) assert(pi[i] == e[i]);

    int pos[32];
    int c = kmp_search("abababab", "abab", pos);
    printf("\"abab\" in \"abababab\" at:");
    for (int i = 0; i < c; i++) printf(" %d", pos[i]);
    printf("  (overlapping matches)\n");
    assert(c == 3 && pos[0] == 0 && pos[1] == 2 && pos[2] == 4);

    c = kmp_search("the cat sat on the mat", "at", pos);
    assert(c == 3);
    return 0;
}
