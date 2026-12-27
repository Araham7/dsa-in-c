/* সমস্যা 07: s আর t কি ISOMORPHIC? (s-এর অক্ষর সামঞ্জস্যপূর্ণভাবে বদলে t পাও;
 *             দুটি আলাদা char একই char-এ map হতে পারে না)।
 *   "egg","add" -> হ্যাঁ;  "foo","bar" -> না;  "badc","baba" -> না
 * দুটি map: s->t আর t->s। প্রতিটি জোড়া (s[i], t[i]) দুটোর সাথেই মিলতে হবে।
 * চমৎকার রূপ: দুটি স্ট্রিংয়ের "প্রথম-দেখা index" pattern তুলনা করো।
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

static void pattern(const char *s, int *p)               /* p[i] = যে index-এ s[i] প্রথম এসেছিল */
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
