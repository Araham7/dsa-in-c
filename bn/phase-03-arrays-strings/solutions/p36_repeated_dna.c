/* সমস্যা 36: DNA স্ট্রিংয়ে (অক্ষর A C G T) একাধিকবার আসা সব
 *             দৈর্ঘ্য-10 substring খোঁজো। প্রতিটি একবার জানাও।
 *   "AAAAACCCCCAAAAACCCCCCAAAAAGGGTTT" -> AAAAACCCCC, CCCCCAAAAA
 * Rolling hash: 4টি অক্ষর 2 বিটে ধরে, তাই 10-অক্ষরের window একটি 20-bit
 * সংখ্যা (কোনো collision নেই!)। Slide: code = ((code << 2) | letter) & mask।
 * কোডগুলো আকার 2^20 (= 4^10)-এর অ্যারেতে গোনো। O(n)।
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "common_rand.h"

static int letter(char c) { return c == 'A' ? 0 : c == 'C' ? 1 : c == 'G' ? 2 : 3; }

/* পুনরাবৃত্ত window-এর প্রথম উপস্থিতির শুরুর index লেখে; গণনা ফেরত দেয় */
int repeated_dna(const char *s, int *starts)
{
    int n = (int)strlen(s), L = 10, k = 0;
    if (n < L) return 0;
    unsigned char *seen = calloc(1 << 20, 1);        /* 0 = কখনো না, 1 = একবার, 2 = জানানো হয়েছে */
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
        for (int i = 0; i < n; i++) r[i] = AC[rnd_range(0, 1)];     /* শুধু A/C: অনেক পুনরাবৃত্তি */
        r[n] = '\0';
        k = repeated_dna(r, st);
        int want = 0;
        for (int i = 0; i + 10 <= n; i++) {          /* brute: পরে পুনরাবৃত্ত, আর প্রথম উপস্থিতি */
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
