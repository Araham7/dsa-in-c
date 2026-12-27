/* Problem 28: Fixed-length strings ke liye LSD radix sort (jaise vehicle number codes,
 *             sab length W ke). Aakhri character se sort karo, phir usse pehle wale se,
 *             ... har position par stable counting sort (256 buckets) use karke.
 * qsort + strcmp se verify kiya.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "sort_check.h"

#define W 6

void radix_strings(char (*s)[W + 1], int n)
{
    char (*tmp)[W + 1] = malloc((n + 1) * sizeof *tmp);
    if (!tmp) return;
    for (int pos = W - 1; pos >= 0; pos--) {
        int count[257] = {0};
        for (int i = 0; i < n; i++) count[(unsigned char)s[i][pos] + 1]++;
        for (int c = 0; c < 256; c++) count[c + 1] += count[c];
        for (int i = 0; i < n; i++) memcpy(tmp[count[(unsigned char)s[i][pos]]++], s[i], W + 1);
        memcpy(s, tmp, n * sizeof *tmp);
    }
    free(tmp);
}

static int cmp_str(const void *a, const void *b) { return strcmp((const char *)a, (const char *)b); }

int main(void)
{
    static char s[2000][W + 1], ref[2000][W + 1];
    const char *alpha = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    for (int t = 0; t < 30; t++) {
        int n = sc_rand(0, 2000);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < W; j++) s[i][j] = alpha[sc_rand(0, 35)];
            s[i][W] = '\0';
            memcpy(ref[i], s[i], W + 1);
        }
        radix_strings(s, n);
        qsort(ref, n, W + 1, cmp_str);
        assert(memcmp(s, ref, (size_t)n * (W + 1)) == 0);
    }
    printf("p28 OK\n");
    return 0;
}
