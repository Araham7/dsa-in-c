/* प्रश्न 10: स्ट्रिंग को जितने ज़्यादा हो सके हिस्सों में बाँटें ताकि हर अक्षर
 *             अधिकतम एक हिस्से में आए। हिस्सों के आकार लौटाएँ।
 *   "ababcbacadefegdehijhklij" -> 9 7 8
 * Greedy: last[c] = c का आख़िरी index। स्ट्रिंग पर चलें current हिस्से का
 * end last[s[i]] तक बढ़ाते हुए; जब i उस end पर पहुँचे, काटें।
 * सभी 2^(n-1) cut positions पर brute force से जाँचा गया।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

int partition_labels(const char *s, int *sizes)
{
    int last[26], n = (int)strlen(s), k = 0, start = 0, end = 0;
    for (int i = 0; i < n; i++) last[s[i] - 'a'] = i;
    for (int i = 0; i < n; i++) {
        if (last[s[i] - 'a'] > end) end = last[s[i] - 'a'];
        if (i == end) { sizes[k++] = end - start + 1; start = i + 1; end = i + 1; }
    }
    return k;
}

int main(void)
{
    int sz[64];
    int k = partition_labels("ababcbacadefegdehijhklij", sz);
    assert(k == 3 && sz[0] == 9 && sz[1] == 7 && sz[2] == 8);
    char s[20];
    for (int it = 0; it < 3000; it++) {
        int n = rnd(1, 14);
        for (int i = 0; i < n; i++) s[i] = (char)('a' + rnd(0, 5));
        s[n] = '\0';
        int best = 0;
        for (int cuts = 0; cuts < (1 << (n - 1)); cuts++) {   /* bit i set = position i के बाद काटें */
            int part[20], p = 0, ok = 1;
            for (int i = 0; i < n; i++) { part[i] = p; if (i < n - 1 && (cuts >> i & 1)) p++; }
            for (int i = 0; i < n && ok; i++) for (int j = i + 1; j < n; j++) if (s[i] == s[j] && part[i] != part[j]) { ok = 0; break; }
            if (ok && p + 1 > best) best = p + 1;
        }
        assert(partition_labels(s, sz) == best);
    }
    printf("p10 OK\n");
    return 0;
}
