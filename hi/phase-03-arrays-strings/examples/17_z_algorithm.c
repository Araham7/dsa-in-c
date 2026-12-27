/*
 * 17_z_algorithm.c
 * ----------------
 * विषय : Z-algorithm। Z[i] = i से शुरू होने वाली सबसे लंबी substring की लंबाई
 *         जो s का PREFIX भी है। सभी i के लिए O(n) में निकाला जाता है।
 *
 *   s = a a b x a a b
 *   Z = - 1 0 0 3 1 0        (Z[4] = 3 क्योंकि "aab" prefix "aab" से मेल खाता है)
 *
 * यह एक window [l, r) रखता है = सबसे दायाँ हिस्सा जो prefix से मेल खाता है।
 * Window के अंदर i के लिए, Z[i] कम से कम min(r - i, Z[i - l]) मुफ़्त में है;
 * फिर सीधी तुलना से बढ़ाएँ। r सिर्फ़ दाएँ जाता है -> कुल O(n)।
 *
 * Pattern matching:  pattern + '$' + text  पर Z निकालें; हर वह i जिसमें
 * Z[i] == m हो एक मेल बताता है।
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

void z_function(const char *s, int n, int *z)
{
    z[0] = n;
    int l = 0, r = 0;                          /* [l, r) s[0 .. r-l) से मेल खाता है */
    for (int i = 1; i < n; i++) {
        z[i] = 0;
        if (i < r) z[i] = (r - i < z[i - l]) ? r - i : z[i - l];   /* पुनः उपयोग */
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;      /* बढ़ाएँ */
        if (i + z[i] > r) { l = i; r = i + z[i]; }
    }
}

int z_search(const char *t, const char *p, int *pos)
{
    int n = (int)strlen(t), m = (int)strlen(p), L = n + m + 1, count = 0;
    char *s = malloc(L + 1);
    int *z = malloc(L * sizeof *z);
    if (!s || !z) { free(s); free(z); return -1; }
    memcpy(s, p, m);
    s[m] = '\1';                               /* separator जो किसी भी स्ट्रिंग में नहीं आता */
    memcpy(s + m + 1, t, n);
    s[L] = '\0';
    z_function(s, L, z);
    for (int i = m + 1; i < L; i++)
        if (z[i] >= m) pos[count++] = i - m - 1;
    free(s);
    free(z);
    return count;
}

int main(void)
{
    const char *s = "aabxaab";
    int z[7];
    z_function(s, 7, z);
    printf("Z of aabxaab:");
    for (int i = 0; i < 7; i++) printf(" %d", z[i]);
    printf("\n");
    assert(z[1] == 1 && z[4] == 3 && z[5] == 1);

    int pos[16];
    int c = z_search("abababab", "aba", pos);
    printf("\"aba\" in \"abababab\": %d matches\n", c);
    assert(c == 3 && pos[2] == 4);
    return 0;
}
