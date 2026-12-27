/* प्रश्न 35: (a) क्या s एक substring दोहराकर बन सकता है?  "abab" -> हाँ ("ab" x2),
 *                 "aba" -> नहीं, "abcabcabcabc" -> हाँ।
 *             (b) s का सबसे छोटा आवर्त (ऐसे सबसे छोटे ब्लॉक की लंबाई, या n)।
 * Prefix function: s के सबसे लंबे border की लंबाई pi[n-1] है। सबसे छोटा
 * आवर्त p = n - pi[n-1] है; s पूरा दोहराव है यदि और केवल यदि pi[n-1] > 0 और n % p == 0।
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
    return (n % p == 0) ? p : n;      /* अगर p n को विभाजित नहीं करता, तो पूरा दोहराव नहीं */
}

int repeated(const char *s) { int n = (int)strlen(s); return n > 0 && smallest_period(s) < n; }

int main(void)
{
    assert(repeated("abab") && !repeated("aba") && repeated("abcabcabcabc") && !repeated("a"));
    assert(smallest_period("abcabcabcabc") == 3 && smallest_period("aaaa") == 1);
    char s[41];
    for (int t = 0; t < 3000; t++) {
        int n = rnd_range(1, 40);
        if (rnd_range(0, 1)) {                     /* कुछ आवर्ती स्ट्रिंग बनाएँ */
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
