/* Problem 16: s1[i] and s2[i] are EQUIVALENT letters (equivalence is reflexive,
 *             symmetric and transitive). Rewrite baseStr using, for every letter,
 *             the SMALLEST letter equivalent to it.
 *   s1 "parker", s2 "morris", base "parser" -> "makkek"
 * Union-find where the ROOT is always the smallest letter: when uniting, attach
 * the bigger root under the smaller one (union by value instead of by size).
 */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "rnd.h"

static int p[26];
static int find(int x) { while (p[x] != x) x = p[x] = p[p[x]]; return x; }

void smallest_equivalent(const char *s1, const char *s2, const char *base, char *out)
{
    for (int i = 0; i < 26; i++) p[i] = i;
    for (int i = 0; s1[i]; i++) {
        int a = find(s1[i] - 'a'), b = find(s2[i] - 'a');
        if (a < b) p[b] = a; else p[a] = b;            /* smaller letter stays the root */
    }
    int i = 0;
    for (; base[i]; i++) out[i] = (char)('a' + find(base[i] - 'a'));
    out[i] = '\0';
}

int main(void)
{
    char out[64];
    smallest_equivalent("parker", "morris", "parser", out); assert(!strcmp(out, "makkek"));
    smallest_equivalent("hello", "world", "hold", out);     assert(!strcmp(out, "hdld"));
    char s1[20], s2[20], b[30];
    for (int it = 0; it < 5000; it++) {
        int n = rnd(0, 15), m = rnd(0, 25);
        for (int i = 0; i < n; i++) { s1[i] = (char)('a' + rnd(0, 7)); s2[i] = (char)('a' + rnd(0, 7)); }
        s1[n] = s2[n] = '\0';
        for (int i = 0; i < m; i++) b[i] = (char)('a' + rnd(0, 9));
        b[m] = '\0';
        smallest_equivalent(s1, s2, b, out);
        char eq[26][26] = {{0}};                       /* reference: transitive closure of the relation */
        for (int i = 0; i < 26; i++) eq[i][i] = 1;
        for (int i = 0; i < n; i++) eq[s1[i] - 'a'][s2[i] - 'a'] = eq[s2[i] - 'a'][s1[i] - 'a'] = 1;
        for (int k = 0; k < 26; k++) for (int i = 0; i < 26; i++) if (eq[i][k]) for (int j = 0; j < 26; j++) if (eq[k][j]) eq[i][j] = 1;
        for (int i = 0; i < m; i++) { int c = 0; while (!eq[b[i] - 'a'][c]) c++; assert(out[i] == 'a' + c); }
    }
    printf("p16 OK\n");
    return 0;
}
