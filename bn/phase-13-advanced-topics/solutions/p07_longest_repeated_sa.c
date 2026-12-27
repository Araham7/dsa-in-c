/* সমস্যা 07: অন্তত K বার (K >= 2) আসা দীর্ঘতম substring, suffix
 *             array দিয়ে: K occurrence = SA ক্রমে K-টি পরপর suffix, যারা
 *             দৈর্ঘ্য min(সেই window-এ LCP)-এর prefix share করে। K-1টি পরপর LCP মানের
 *             window-এ maximise করো (sliding window minimum, বা শুধু একটি loop)।
 *   "banana", K = 2 -> "ana";  K = 3 -> "a"
 * (Phase 8 K = 2 hashing + binary search দিয়ে সমাধান করেছিল।)
 * Brute force গণনা দিয়ে যাচাই।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "sa.h"
#include "rnd.h"

int longest_k_times(const char *s, int n, int K, int *start)
{
    int sa[2000], lcp[2000], best = 0;
    *start = 0;
    if (n < K) return 0;
    sa_build(s, n, sa); lcp_build(s, n, sa, lcp);
    for (int i = 1; i + K - 2 < n; i++) {              /* window lcp[i .. i+K-2] suffix sa[i-1 .. i+K-2] ঢাকে */
        int m = 1 << 30;
        for (int j = i; j <= i + K - 2; j++) if (lcp[j] < m) m = lcp[j];
        if (m > best) { best = m; *start = sa[i]; }
    }
    return best;
}

int main(void)
{
    int st;
    assert(longest_k_times("banana", 6, 2, &st) == 3 && !strncmp("banana" + st, "ana", 3));
    assert(longest_k_times("banana", 6, 3, &st) == 1);
    char s[200];
    for (int it = 0; it < 1000; it++) {
        int n = rnd(1, 80), K = rnd(2, 4);
        for (int i = 0; i < n; i++) s[i] = (char)('a' + rnd(0, 1));
        s[n] = '\0';
        int want = 0;
        for (int L = n; L >= 1 && !want; L--)
            for (int i = 0; i + L <= n && !want; i++) {
                int c = 0;
                for (int j = 0; j + L <= n; j++) c += !strncmp(s + i, s + j, L);
                if (c >= K) want = L;
            }
        int got = longest_k_times(s, n, K, &st);
        assert(got == want);
        if (got) { int c = 0; for (int j = 0; j + got <= n; j++) c += !strncmp(s + st, s + j, got); assert(c >= K); }
    }
    printf("p07 OK\n");
    return 0;
}
