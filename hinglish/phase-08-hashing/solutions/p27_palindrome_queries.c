/* Problem 27: Kai queries "kya s[l..r] palindrome hai?" ka jawab har ek O(1) mein do.
 * s AUR reverse(s) ka rolling hash banao. s[l..r] palindrome hai agar aur sirf agar uska
 * forward hash ulta padhe gaye usi tukde ke hash ke barabar ho, jo
 * rev[n-1-r .. n-1-l] hai.  O(n) preprocessing, har query O(1).
 * Bonus: har centre ko radius par binary search ke saath try karke sabse lamba palindromic substring
 * (O(n log n)), brute force se jaancha gaya.
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rhash.h"
#include "rnd.h"

typedef struct { RHash f, r; int n; } Pal;

void pal_build(Pal *p, const char *s)
{
    int n = (int)strlen(s);
    char rev[4096];
    for (int i = 0; i < n; i++) rev[i] = s[n - 1 - i];
    p->n = n;
    rh_build(&p->f, s, n);
    rh_build(&p->r, rev, n);
}
int is_pal(const Pal *p, int l, int r) { int len = r - l + 1; return rh_get(&p->f, l, len) == rh_get(&p->r, p->n - 1 - r, len); }
void pal_free(Pal *p) { rh_free(&p->f); rh_free(&p->r); }

int longest_pal(const Pal *p, int *start)            /* odd aur even centres, radius par binary search */
{
    int best = p->n ? 1 : 0;
    *start = 0;
    for (int c = 0; c < p->n; c++) {
        int lo = 0, hi = c < p->n - 1 - c ? c : p->n - 1 - c;     /* odd: s[c-k..c+k] */
        while (lo < hi) { int mid = (lo + hi + 1) / 2; if (is_pal(p, c - mid, c + mid)) lo = mid; else hi = mid - 1; }
        if (2 * lo + 1 > best) { best = 2 * lo + 1; *start = c - lo; }
        if (c + 1 < p->n && is_pal(p, c, c + 1)) {                /* even: s[c-k+1..c+k] */
            lo = 1; hi = c + 1 < p->n - 1 - c ? c + 1 : p->n - 1 - c;
            while (lo < hi) { int mid = (lo + hi + 1) / 2; if (is_pal(p, c - mid + 1, c + mid)) lo = mid; else hi = mid - 1; }
            if (2 * lo > best) { best = 2 * lo; *start = c - lo + 1; }
        }
    }
    return best;
}

static int slow_pal(const char *s, int l, int r) { while (l < r) if (s[l++] != s[r--]) return 0; return 1; }

int main(void)
{
    Pal p;
    int st;
    pal_build(&p, "forgeeksskeegfor");
    assert(longest_pal(&p, &st) == 10 && st == 3);
    pal_free(&p);
    char s[300];
    for (int t = 0; t < 300; t++) {
        int n = rnd(1, 250);
        for (int i = 0; i < n; i++) s[i] = (char)('a' + rnd(0, 1));
        s[n] = '\0';
        pal_build(&p, s);
        int want = 0;
        for (int l = 0; l < n; l++) for (int r = l; r < n; r++) {
            int sp = slow_pal(s, l, r);
            assert(is_pal(&p, l, r) == sp);
            if (sp && r - l + 1 > want) want = r - l + 1;
        }
        assert(longest_pal(&p, &st) == want && slow_pal(s, st, st + want - 1));
        pal_free(&p);
    }
    printf("p27 OK\n");
    return 0;
}
