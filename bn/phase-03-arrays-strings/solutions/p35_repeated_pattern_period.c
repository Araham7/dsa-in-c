/* সমস্যা 35: (a) s কি একটি substring পুনরাবৃত্তি করে গড়া যায়?  "abab" -> হ্যাঁ ("ab" x2),
 *                 "aba" -> না, "abcabcabcabc" -> হ্যাঁ।
 *             (b) s-এর ক্ষুদ্রতম পর্যায় (এমন ক্ষুদ্রতম ব্লকের দৈর্ঘ্য, বা n)।
 * Prefix function: s-এর দীর্ঘতম border-এর দৈর্ঘ্য pi[n-1]। ক্ষুদ্রতম
 * পর্যায় p = n - pi[n-1]; s পূর্ণ পুনরাবৃত্তি যদি ও কেবল যদি pi[n-1] > 0 আর n % p == 0।
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "common_rand.h"

int smallest_period(const char *s)
{
    int n = (int)strlen(s);
    if (n == 0) return 0;
    int *pi = malloc(n * sizeof *pi);
    if (!pi) return -1;
    pi[0] = 0;
    for (int i = 1, k = 0; i < n; i++) {
        while (k > 0 && s[i] != s[k]) k = pi[k - 1];
        if (s[i] == s[k]) k++;
        pi[i] = k;
    }
    int p = n - pi[n - 1];
    free(pi);
    return (n % p == 0) ? p : n;      /* p যদি n-কে ভাগ না করে, পূর্ণ পুনরাবৃত্তি নয় */
}

int repeated(const char *s) { int n = (int)strlen(s); return n > 0 && smallest_period(s) < n; }

int main(void)
{
    assert(repeated("abab") && !repeated("aba") && repeated("abcabcabcabc") && !repeated("a"));
    assert(smallest_period("abcabcabcabc") == 3 && smallest_period("aaaa") == 1);
    char s[41];
    for (int t = 0; t < 3000; t++) {
        int n = rnd_range(1, 40);
        if (rnd_range(0, 1)) {                     /* কিছু পর্যায়বৃত্ত স্ট্রিং বানাও */
            int p = rnd_range(1, n);
            for (int i = 0; i < p; i++) s[i] = (char)('a' + rnd_range(0, 1));
            for (int i = p; i < n; i++) s[i] = s[i - p];
        } else for (int i = 0; i < n; i++) s[i] = (char)('a' + rnd_range(0, 1));
        s[n] = '\0';
        int want = n;
        for (int p = 1; p < n; p++) {
            if (n % p) continue;
            int ok = 1;
            for (int i = p; i < n; i++) if (s[i] != s[i - p]) { ok = 0; break; }
            if (ok) { want = p; break; }
        }
        assert(smallest_period(s) == want);
    }
    printf("p35 OK\n");
    return 0;
}
