/* Problem 36: DNA string (letters A C G T) mein ek se zyada baar aane wali saari
 *             length-10 substrings dhoondho. Har aisi substring ek baar batao.
 *   "AAAAACCCCCAAAAACCCCCCAAAAAGGGTTT" -> AAAAACCCCC, CCCCCAAAAA
 * Rolling hash: 4 letters 2 bits mein aate hain, isliye 10-letter window ek 20-bit
 * number hai (koi collision nahi!). Slide: code = ((code << 2) | letter) & mask.
 * Codes ko size 2^20 (= 4^10) ke array mein gino. O(n).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "common_rand.h"

static int letter(char c) { return c == 'A' ? 0 : c == 'C' ? 1 : c == 'G' ? 2 : 3; }

/* dohraayi windows ki pehli ghatnaon ke start indices likhta hai; ginti return karta hai */
int repeated_dna(const char *s, int *starts)
{
    int n = (int)strlen(s), L = 10, k = 0;
    if (n < L) return 0;
    unsigned char *seen = calloc(1 << 20, 1);        /* 0 = kabhi nahi, 1 = ek baar, 2 = bataya ja chuka */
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
        for (int i = 0; i < n; i++) r[i] = AC[rnd_range(0, 1)];     /* sirf A/C: bahut dohraav */
        r[n] = '\0';
        k = repeated_dna(r, st);
        int want = 0;
        for (int i = 0; i + 10 <= n; i++) {          /* brute: baad mein dohraaya, aur pehli ghatna */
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
