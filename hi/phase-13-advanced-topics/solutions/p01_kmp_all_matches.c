/* प्रश्न 01: KMP से text में pattern की सभी occurrences खोजें, और यह भी गिनें
 *             कि pattern का हर PREFIX text में कितनी बार आता है।
 * Part 2 trick: text पर KMP automaton चलाएँ; हर text position पर
 * matched लंबाई j का मतलब prefix j यहाँ ख़त्म होता है - और उसके सभी BORDERS भी
 * (pi[j-1], pi[pi[j-1]-1], ...)। j को सीधे गिनें, फिर आख़िर में एक बार counts को
 * border chain में नीचे भेजें (लंबे prefixes पहले)।  O(n + m)।
 * Brute force से जाँचा।
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

static void prefix_function(const char *p, int m, int *pi)
{
    pi[0] = 0;
    for (int i = 1, k = 0; i < m; i++) { while (k && p[i] != p[k]) k = pi[k - 1]; if (p[i] == p[k]) k++; pi[i] = k; }
}

/* matches[] = start positions; cnt[len] = लंबाई len (1..m) के prefix की occurrences */
int kmp(const char *t, const char *p, int *matches, long long *cnt)
{
    int n = (int)strlen(t), m = (int)strlen(p), k = 0;
    int *pi = malloc(m * sizeof(int));
    prefix_function(p, m, pi);
    for (int len = 0; len <= m; len++) cnt[len] = 0;
    for (int i = 0, j = 0; i < n; i++) {
        while (j && t[i] != p[j]) j = pi[j - 1];
        if (t[i] == p[j]) j++;
        cnt[j]++;                                      /* prefix j i पर ख़त्म होता है */
        if (j == m) { matches[k++] = i - m + 1; j = pi[j - 1]; }
    }
    for (int len = m; len >= 1; len--) if (pi[len - 1]) cnt[pi[len - 1]] += cnt[len];   /* borders भी वहाँ ख़त्म होते हैं */
    free(pi);
    return k;
}

int main(void)
{
    char t[400], p[10];
    int mt[400];
    long long cnt[11];
    for (int it = 0; it < 5000; it++) {
        int n = rnd(0, 300), m = rnd(1, 8);
        for (int i = 0; i < n; i++) t[i] = (char)('a' + rnd(0, 1));
        for (int i = 0; i < m; i++) p[i] = (char)('a' + rnd(0, 1));
        t[n] = p[m] = '\0';
        int k = kmp(t, p, mt, cnt), j = 0;
        for (int i = 0; i + m <= n; i++) if (!strncmp(t + i, p, m)) { assert(j < k && mt[j] == i); j++; }
        assert(j == k);
        for (int len = 1; len <= m; len++) {
            long long want = 0;
            for (int i = 0; i + len <= n; i++) want += !strncmp(t + i, p, len);
            assert(cnt[len] == want);
        }
    }
    printf("p01 OK\n");
    return 0;
}
