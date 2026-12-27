/* प्रश्न 07: क्या s और t ISOMORPHIC हैं? (s के अक्षरों को लगातार बदलकर t पाएँ;
 *             दो अलग chars समान char पर map नहीं हो सकते)।
 *   "egg","add" -> हाँ;  "foo","bar" -> नहीं;  "badc","baba" -> नहीं
 * दो maps: s->t और t->s। हर जोड़ी (s[i], t[i]) दोनों से सहमत होनी चाहिए।
 * बढ़िया variant: दोनों स्ट्रिंग का "पहली-बार-देखा index" pattern compare करें।
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

int isomorphic(const char *s, const char *t)
{
    if (strlen(s) != strlen(t)) return 0;
    int fwd[256], bwd[256];
    for (int i = 0; i < 256; i++) fwd[i] = bwd[i] = -1;
    for (; *s; s++, t++) {
        int a = (unsigned char)*s, b = (unsigned char)*t;
        if (fwd[a] == -1 && bwd[b] == -1) { fwd[a] = b; bwd[b] = a; }
        else if (fwd[a] != b || bwd[b] != a) return 0;
    }
    return 1;
}

static void pattern(const char *s, int *p)               /* p[i] = वह index जहाँ s[i] पहली बार आया */
{
    for (int i = 0; s[i]; i++) { int j = 0; while (s[j] != s[i]) j++; p[i] = j; }
}

int main(void)
{
    assert(isomorphic("egg", "add") && !isomorphic("foo", "bar") && isomorphic("paper", "title") && !isomorphic("badc", "baba"));
    char s[20], t[20];
    int ps[20], pt[20];
    for (int k = 0; k < 50000; k++) {
        int n = rnd(0, 12);
        for (int i = 0; i < n; i++) { s[i] = (char)('a' + rnd(0, 3)); t[i] = (char)('p' + rnd(0, 3)); }
        s[n] = t[n] = '\0';
        pattern(s, ps); pattern(t, pt);
        assert(isomorphic(s, t) == (memcmp(ps, pt, n * sizeof(int)) == 0));
    }
    printf("p07 OK\n");
    return 0;
}
