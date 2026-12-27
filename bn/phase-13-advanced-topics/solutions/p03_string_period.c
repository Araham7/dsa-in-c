/* সমস্যা 03: Prefix function দিয়ে স্ট্রিংয়ের ক্ষুদ্রতম PERIOD, আর "s কি একটি পুনরাবৃত্ত
 *             block দিয়ে তৈরি?"   "abcabcab" -> period 3 (পূর্ণ পুনরাবৃত্তি নয়);
 *             "abab" -> period 2 আর হ্যাঁ;  "aba" -> period 2, না
 * তথ্য: ক্ষুদ্রতম period p (সব বৈধ i-এর জন্য s[i] == s[i+p]) হলো n - pi[n-1]।
 * s তার প্রথম p char-এর পূর্ণ copy যদি p, n-কে ভাগ করে (আর p < n)।
 * (Phase 8 পূর্ণ-পুনরাবৃত্তি hashing দিয়ে করেছিল; এটি নির্ভুল আর O(n)।)
 * সব p-তে brute force দিয়ে যাচাই।
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

int period(const char *s, int *repeated)
{
    int n = (int)strlen(s);
    if (!n) { *repeated = 0; return 0; }
    int *pi = malloc(n * sizeof(int));
    pi[0] = 0;
    for (int i = 1, k = 0; i < n; i++) { while (k && s[i] != s[k]) k = pi[k - 1]; if (s[i] == s[k]) k++; pi[i] = k; }
    int p = n - pi[n - 1];
    *repeated = p < n && n % p == 0;
    free(pi);
    return p;
}

int main(void)
{
    int rep;
    assert(period("abcabcab", &rep) == 3 && !rep && period("abab", &rep) == 2 && rep && period("aba", &rep) == 2 && !rep);
    char s[300];
    for (int it = 0; it < 5000; it++) {
        int n = rnd(1, 200), blk = rnd(1, 6);
        for (int i = 0; i < n; i++) s[i] = i < blk ? (char)('a' + rnd(0, 1)) : s[i - blk];   /* প্রায়ই periodic */
        if (rnd(0, 3) == 0) s[rnd(0, n - 1)] = (char)('a' + rnd(0, 1));
        s[n] = '\0';
        int want = n;
        for (int p = 1; p <= n; p++) { int ok = 1; for (int i = 0; i + p < n && ok; i++) ok = s[i] == s[i + p]; if (ok) { want = p; break; } }
        assert(period(s, &rep) == want && rep == (want < n && n % want == 0));
    }
    printf("p03 OK\n");
    return 0;
}
