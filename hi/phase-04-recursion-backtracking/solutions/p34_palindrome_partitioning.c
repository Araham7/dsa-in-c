/* प्रश्न 34: स्ट्रिंग को ऐसे टुकड़ों में तोड़ें जो सभी पैलिंड्रोम हों; हर
 *             तरीका सूचीबद्ध करें।  "aab" -> [a,a,b] [aa,b]
 * हर चरण पर विकल्प: अगला टुकड़ा कहाँ ख़त्म हो (end = start .. n-1);
 * सिर्फ़ तब अनुमत जब s[start..end] पैलिंड्रोम हो।
 * pal[i][j] पहले से निकालें (O(n^2)) ताकि हर जाँच O(1) हो।
 * गिनती मिलान: सभी 2^(n-1) cut patterns पर brute force।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "common_rand.h"

#define MX 16
static char s[MX + 1];
static int n, pal[MX][MX];
static long long count;

void partition(int start)
{
    if (start == n) { count++; return; }
    for (int end = start; end < n; end++)
        if (pal[start][end]) partition(end + 1);
}

void build(void)
{
    for (int i = n - 1; i >= 0; i--)
        for (int j = i; j < n; j++)
            pal[i][j] = (s[i] == s[j]) && (j - i < 2 || pal[i + 1][j - 1]);
}

int is_pal(int i, int j) { while (i < j) if (s[i++] != s[j--]) return 0; return 1; }

int main(void)
{
    strcpy(s, "aab"); n = 3; build(); count = 0; partition(0); assert(count == 2);
    for (int t = 0; t < 300; t++) {
        n = rnd_range(1, MX);
        for (int i = 0; i < n; i++) s[i] = (char)('a' + rnd_range(0, 1));
        s[n] = 0;
        build();
        count = 0; partition(0);
        long long want = 0;
        for (int cuts = 0; cuts < (1 << (n - 1)); cuts++) {   /* bit i = स्थान i के बाद cut */
            int ok = 1, start = 0;
            for (int i = 0; i < n && ok; i++)
                if (i == n - 1 || (cuts >> i & 1)) { ok = is_pal(start, i); start = i + 1; }
            want += ok;
        }
        assert(count == want);
    }
    printf("p34 OK\n");
    return 0;
}
