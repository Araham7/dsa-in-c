/*
 * 15_kmp.c
 * --------
 * विषय : O(n + m) में Knuth-Morris-Pratt (KMP) pattern matching।
 *
 * सीधा matcher mismatch के बाद शुरू से दोबारा चलता है: सबसे बुरा मामला O(n*m)
 * (टेक्स्ट "aaaa...ab", pattern "aaab")। KMP टेक्स्ट में कभी पीछे नहीं जाता।
 *
 * PREFIX FUNCTION (failure function):
 *   pi[i] = p[0..i] का सबसे लंबा उचित prefix जो p[0..i] का
 *           suffix भी है, उसकी लंबाई।
 *
 *   p   =  a  b  a  b  a  c  a
 *   pi  =  0  0  1  2  3  0  1
 *   जैसे p[0..4] = "ababa": prefix "aba" == suffix "aba" -> pi[4] = 3
 *
 * j अक्षर मिलाने के बाद mismatch पर, हम जानते हैं टेक्स्ट
 * p[0..j-1] पर ख़त्म होता है, इसलिए ऐसे आगे बढ़ सकते हैं जैसे pi[j-1] अक्षर मेल खाए हों -
 * टेक्स्ट दोबारा पढ़ने की ज़रूरत नहीं।
 *
 * तरकीब: prefix function को  pattern + '#' + text  पर चलाने से हर वह
 * स्थान मिलता है जहाँ pi == m: वही मेल हैं।
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

void prefix_function(const char *p, int m, int *pi)
{
    pi[0] = 0;
    int k = 0;                                /* वर्तमान मेल खाए prefix की लंबाई */
    for (int i = 1; i < m; i++) {
        while (k > 0 && p[i] != p[k]) k = pi[k - 1];   /* पीछे हटें */
        if (p[i] == p[k]) k++;
        pi[i] = k;
    }
}

/* t में p की सभी घटनाएँ प्रिंट और गिनता है */
int kmp_search(const char *t, const char *p, int *positions)
{
    int n = (int)strlen(t), m = (int)strlen(p), count = 0;
    if (m == 0) return 0;
    int *pi = malloc(m * sizeof *pi);
    if (!pi) return -1;
    prefix_function(p, m, pi);
    int j = 0;                                /* अब तक मेल खाए p के अक्षर */
    for (int i = 0; i < n; i++) {
        while (j > 0 && t[i] != p[j]) j = pi[j - 1];   /* mismatch: pattern खिसकाएँ */
        if (t[i] == p[j]) j++;
        if (j == m) {                         /* i पर ख़त्म पूरा मेल */
            positions[count++] = i - m + 1;
            j = pi[j - 1];                    /* जारी रखें: मेल overlap कर सकते हैं */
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
