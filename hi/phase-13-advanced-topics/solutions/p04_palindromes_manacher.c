/* प्रश्न 04: s के हर prefix के लिए, उसके सबसे लंबे palindromic SUFFIX की लंबाई
 *             ("यहाँ ख़त्म palindrome कितना लंबा है?"), Manacher के
 *             radii से O(n) में। साथ ही कुल सबसे लंबा palindromic substring।
 * d[i] ("#a#b#" string की position i पर radius) से, i पर centred palindrome
 * original index (i + d[i]) / 2 - 1 पर ख़त्म होता है। वहाँ ख़त्म best लंबाई record करें,
 * फिर propagate करें: e पर ख़त्म लंबाई L के palindrome में e-1 पर ख़त्म लंबाई L-2 का
 * एक होता है (दोनों ends हटाएँ), इसलिए best[e-1] >= best[e] - 2 (दाएँ से बाएँ scan)।
 * Brute force से जाँचा।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

void pal_suffix_lengths(const char *s, int *best)      /* best[e] = e पर ख़त्म सबसे लंबा palindrome */
{
    int n = (int)strlen(s), m = 2 * n + 1, d[4001];
    char t[4001];
    for (int i = 0; i < m; i++) t[i] = i % 2 ? s[i / 2] : '#';
    for (int e = 0; e < n; e++) best[e] = 1;
    for (int i = 0, c = 0, r = 0; i < m; i++) {
        d[i] = i < r ? (d[2 * c - i] < r - i ? d[2 * c - i] : r - i) : 0;
        while (i - d[i] - 1 >= 0 && i + d[i] + 1 < m && t[i - d[i] - 1] == t[i + d[i] + 1]) d[i]++;
        if (i + d[i] > r) { c = i; r = i + d[i]; }
        if (d[i]) { int e = (i + d[i]) / 2 - 1; if (d[i] > best[e]) best[e] = d[i]; }   /* लंबाई d[i] e पर ख़त्म */
    }
    for (int e = n - 1; e > 0; e--) if (best[e] - 2 > best[e - 1]) best[e - 1] = best[e] - 2;
}

static int ispal(const char *s, int i, int j) { while (i < j) if (s[i++] != s[j--]) return 0; return 1; }

int main(void)
{
    char s[2001];
    int best[2001];
    for (int it = 0; it < 2000; it++) {
        int n = rnd(1, it < 1950 ? 80 : 2000);
        for (int i = 0; i < n; i++) s[i] = (char)('a' + rnd(0, 1));
        s[n] = '\0';
        pal_suffix_lengths(s, best);
        if (n <= 80) for (int e = 0; e < n; e++) { int L = e + 1; while (!ispal(s, e - L + 1, e)) L--; assert(best[e] == L); }
    }
    printf("p04 OK\n");
    return 0;
}
