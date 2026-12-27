/* সমস্যা 01: KMP দিয়ে text-এ pattern-এর সব occurrence খোঁজো, আর এটাও গোনো
 *             যে pattern-এর প্রতিটি PREFIX text-এ কতবার আসে।
 * অংশ 2 কৌশল: text-এ KMP automaton চালাও; প্রতিটি text অবস্থানে
 * মেলা দৈর্ঘ্য j মানে prefix j এখানে শেষ - আর তার সব BORDER-ও
 * (pi[j-1], pi[pi[j-1]-1], ...)। j সরাসরি গোনো, তারপর শেষে একবার count-গুলো
 * border chain ধরে নিচে পাঠাও (লম্বা prefix আগে)।  O(n + m)।
 * Brute force দিয়ে যাচাই।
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

/* matches[] = শুরুর অবস্থান; cnt[len] = len (1..m) দৈর্ঘ্যের prefix-এর occurrence */
int kmp(const char *t, const char *p, int *matches, long long *cnt)
{
    int n = (int)strlen(t), m = (int)strlen(p), k = 0;
    int *pi = malloc(m * sizeof(int));
    prefix_function(p, m, pi);
    for (int len = 0; len <= m; len++) cnt[len] = 0;
    for (int i = 0, j = 0; i < n; i++) {
        while (j && t[i] != p[j]) j = pi[j - 1];
        if (t[i] == p[j]) j++;
        cnt[j]++;                                      /* prefix j i-তে শেষ হয় */
        if (j == m) { matches[k++] = i - m + 1; j = pi[j - 1]; }
    }
    for (int len = m; len >= 1; len--) if (pi[len - 1]) cnt[pi[len - 1]] += cnt[len];   /* border-ও সেখানে শেষ হয় */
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
