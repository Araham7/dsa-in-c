/* प्रश्न 36: DNA स्ट्रिंग (अक्षर A C G T) में एक से ज़्यादा बार आने वाली सभी
 *             लंबाई-10 substrings खोजें। हर ऐसी substring एक बार बताएँ।
 *   "AAAAACCCCCAAAAACCCCCCAAAAAGGGTTT" -> AAAAACCCCC, CCCCCAAAAA
 * Rolling hash: 4 अक्षर 2 बिट में आते हैं, इसलिए 10-अक्षर window एक 20-bit
 * संख्या है (कोई collision नहीं!)। Slide: code = ((code << 2) | letter) & mask।
 * कोड को आकार 2^20 (= 4^10) के ऐरे में गिनें। O(n)।
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "common_rand.h"

static int letter(char c) { return c == 'A' ? 0 : c == 'C' ? 1 : c == 'G' ? 2 : 3; }

/* दोहराई windows की पहली घटनाओं के शुरुआती indices लिखता है; गिनती लौटाता है */
int repeated_dna(const char *s, int *starts)
{
    int n = (int)strlen(s), L = 10, k = 0;
    if (n < L) return 0;
    unsigned char *seen = calloc(1 << 20, 1);        /* 0 = कभी नहीं, 1 = एक बार, 2 = बताया जा चुका */
    if (!seen) return -1;
    unsigned code = 0, mask = (1u << 20) - 1;
    for (int i = 0; i < n; i++) {
        code = ((code << 2) | (unsigned)letter(s[i])) & mask;
        if (i >= L - 1) {
            if (seen[code] == 1) { starts[k++] = i - L + 1; seen[code] = 2; }
            else if (seen[code] == 0) seen[code] = 1;
        }
    }
    free(seen);
    return k;
}

int main(void)
{
    const char *s = "AAAAACCCCCAAAAACCCCCCAAAAAGGGTTT";
    int st[200];
    int k = repeated_dna(s, st);
    assert(k == 2);
    assert(strncmp(s + st[0], "AAAAACCCCC", 10) == 0 && strncmp(s + st[1], "CCCCCAAAAA", 10) == 0);

    char r[301];
    const char *AC = "ACGT";
    for (int t = 0; t < 100; t++) {
        int n = rnd_range(0, 300);
        for (int i = 0; i < n; i++) r[i] = AC[rnd_range(0, 1)];     /* सिर्फ़ A/C: बहुत दोहराव */
        r[n] = '\0';
        k = repeated_dna(r, st);
        int want = 0;
        for (int i = 0; i + 10 <= n; i++) {          /* brute: बाद में दोहराया, और पहली घटना */
            int earlier = 0, later = 0;
            for (int j = 0; j < i; j++) if (!strncmp(r + i, r + j, 10)) earlier = 1;
            for (int j = i + 1; j + 10 <= n; j++) if (!strncmp(r + i, r + j, 10)) later = 1;
            if (!earlier && later) want++;
        }
        assert(k == want);
    }
    printf("p36 OK\n");
    return 0;
}
