/* সমস্যা 06: Ransom note কি magazine-এর অক্ষর দিয়ে বানানো যায়
 *             (magazine-এর প্রতিটি অক্ষর সর্বোচ্চ একবার)?   তারপর একটি শব্দ সংস্করণ:
 *             note-এর শব্দ কি magazine-এর শব্দ থেকে কাটা যায়?
 * অক্ষর: magazine থেকে count[26], note বিয়োগ করো; কোনো ঋণাত্মক -> না।
 * শব্দ:   string-hash map শব্দ -> count (শব্দের hash + strcmp দিয়ে যাচাই)।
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

/* শব্দ সংস্করণ, শব্দ একক space-এ আলাদা, সর্বোচ্চ 64টি distinct শব্দ */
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
        char used[30] = {0};                             /* greedy brute: note-এর প্রতিটি অক্ষরে একটি অব্যবহৃত magazine অক্ষর খোঁজো */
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
