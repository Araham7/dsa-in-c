/* Problem 22: All 10-letter DNA sequences (A, C, G, T) that occur more than once.
 *   "AAAAACCCCCAAAAACCCCCCAAAAAGGGTTT" -> "AAAAACCCCC", "CCCCCAAAAA"
 * Each letter needs only 2 bits, so a 10-letter window is a 20-bit number:
 * an EXACT rolling hash (no collisions). Slide: code = ((code << 2) | c) & 0xFFFFF.
 * With 2^20 possible codes, a plain byte array counts them (direct addressing).
 * Output each repeated sequence once, in order of its SECOND occurrence.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

static int code_of(char c) { return c == 'A' ? 0 : c == 'C' ? 1 : c == 'G' ? 2 : 3; }

int repeated_dna(const char *s, char out[][11])
{
    int n = (int)strlen(s), k = 0;
    unsigned char *seen = calloc(1 << 20, 1);            /* 0 = never, 1 = once, 2 = already reported */
    unsigned code = 0;
    for (int i = 0; i < n; i++) {
        code = ((code << 2) | (unsigned)code_of(s[i])) & 0xFFFFF;
        if (i < 9) continue;
        if (seen[code] == 1) { memcpy(out[k], s + i - 9, 10); out[k][10] = '\0'; k++; }
        if (seen[code] < 2) seen[code]++;
    }
    free(seen);
    return k;
}

int main(void)
{
    char out[200][11];
    int k = repeated_dna("AAAAACCCCCAAAAACCCCCCAAAAAGGGTTT", out);
    assert(k == 2 && strcmp(out[0], "AAAAACCCCC") == 0 && strcmp(out[1], "CCCCCAAAAA") == 0);
    assert(repeated_dna("AAAAAAAAAAAAA", out) == 1);
    char s[200], want[200][11];
    for (int t = 0; t < 300; t++) {
        int n = rnd(0, 150);
        for (int i = 0; i < n; i++) s[i] = "ACGT"[rnd(0, 1)];    /* only A/C so repeats are common */
        s[n] = '\0';
        int w = 0;
        for (int i = 0; i + 10 <= n; i++) {              /* brute: report at the 2nd occurrence */
            int before = 0;
            for (int j = 0; j < i; j++) before += memcmp(s + j, s + i, 10) == 0;
            if (before == 1) { memcpy(want[w], s + i, 10); want[w][10] = '\0'; w++; }
        }
        k = repeated_dna(s, out);
        assert(k == w);
        for (int i = 0; i < k; i++) assert(strcmp(out[i], want[i]) == 0);
    }
    printf("p22 OK\n");
    return 0;
}
