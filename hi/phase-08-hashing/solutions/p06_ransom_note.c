/* प्रश्न 06: क्या ransom note एक magazine के अक्षरों से बन सकता है
 *             (magazine का हर अक्षर अधिकतम एक बार)?   फिर एक शब्द संस्करण:
 *             क्या note के शब्द magazine के शब्दों से काटे जा सकते हैं?
 * अक्षर: magazine से count[26], note घटाएँ; कोई ऋणात्मक -> नहीं।
 * शब्द:   string-hash map शब्द -> count (शब्द का hash + strcmp से verify)।
 */
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <assert.h>
#include "rnd.h"

int can_construct(const char *note, const char *mag)
{
    int c[26] = {0};
    for (; *mag; mag++) c[*mag - 'a']++;
    for (; *note; note++) if (--c[*note - 'a'] < 0) return 0;
    return 1;
}

/* शब्द संस्करण, शब्द एक-एक space से अलग, अधिकतम 64 distinct शब्द */
#define MAXD 64
static uint32_t fnv(const char *s, int n) { uint32_t h = 2166136261u; while (n--) { h ^= (unsigned char)*s++; h *= 16777619u; } return h; }
typedef struct { char w[32]; int cnt; uint32_t h; int used; } Slot;

static Slot *lookup(Slot *t, const char *w, int n, int create)
{
    uint32_t h = fnv(w, n);
    for (uint32_t i = h & (2 * MAXD - 1); ; i = (i + 1) & (2 * MAXD - 1)) {
        if (!t[i].used) {
            if (!create) return NULL;
            t[i].used = 1; t[i].h = h; t[i].cnt = 0; memcpy(t[i].w, w, n); t[i].w[n] = '\0';
            return &t[i];
        }
        if (t[i].h == h && (int)strlen(t[i].w) == n && memcmp(t[i].w, w, n) == 0) return &t[i];
    }
}

int can_construct_words(const char *note, const char *mag)
{
    Slot t[2 * MAXD] = {{{0}, 0, 0, 0}};
    for (const char *p = mag; *p; ) {
        int n = (int)strcspn(p, " ");
        lookup(t, p, n, 1)->cnt++;
        p += n; if (*p) p++;
    }
    for (const char *p = note; *p; ) {
        int n = (int)strcspn(p, " ");
        Slot *s = lookup(t, p, n, 0);
        if (!s || --s->cnt < 0) return 0;
        p += n; if (*p) p++;
    }
    return 1;
}

int main(void)
{
    assert(!can_construct("a", "b") && !can_construct("aa", "ab") && can_construct("aa", "aab") && can_construct("", "x"));
    assert(can_construct_words("give me money", "money is what you give me"));
    assert(!can_construct_words("give give", "give me"));
    char n[30], m[30];
    for (int t = 0; t < 20000; t++) {
        int a = rnd(0, 10), b = rnd(0, 20);
        for (int i = 0; i < a; i++) n[i] = (char)('a' + rnd(0, 4));
        n[a] = '\0';
        for (int i = 0; i < b; i++) m[i] = (char)('a' + rnd(0, 4));
        m[b] = '\0';
        char used[30] = {0};                             /* greedy brute: note के हर अक्षर के लिए एक बिना इस्तेमाल किया magazine अक्षर खोजें */
        int want = 1;
        for (int i = 0; i < a && want; i++) {
            int j = 0;
            while (j < b && (used[j] || m[j] != n[i])) j++;
            if (j == b) want = 0; else used[j] = 1;
        }
        assert(can_construct(n, m) == want);
    }
    printf("p06 OK\n");
    return 0;
}
