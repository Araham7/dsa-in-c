/* Problem 07: Kya s aur t ISOMORPHIC hain? (s ke characters ko lagaataar badalkar t pao;
 *             do alag chars same char par map nahi ho sakte).
 *   "egg","add" -> haan;  "foo","bar" -> nahi;  "badc","baba" -> nahi
 * Do maps: s->t aur t->s. Har jodi (s[i], t[i]) dono se sahmat honi chahiye.
 * Badhiya variant: dono strings ka "pehli-baar-dekha index" pattern compare karo.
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

static void pattern(const char *s, int *p)               /* p[i] = woh index jahan s[i] pehli baar aaya */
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
