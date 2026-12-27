/* Problem 17: Equations like "a==b" and "b!=c" over single-letter variables.
 *             Can ALL be satisfied at once?
 *   ["a==b","b!=a"] -> no;  ["a==b","b==c","a==c"] -> yes;  ["a==b","b!=c","c==a"] -> no
 * Two passes: first unite all "==" pairs; then every "!=" pair must be in
 * DIFFERENT sets. (Order matters: do all equalities first.)
 * Checked by brute force: with 5 variables, try every way to give each one a
 * value 0..4 (5 values are enough for all 5 to be different if needed).
 */
#include <stdio.h>
#include <assert.h>
#include "rnd.h"

static int p[26];
static int find(int x) { while (p[x] != x) x = p[x] = p[p[x]]; return x; }

int satisfiable(char (*eq)[5], int n)
{
    for (int i = 0; i < 26; i++) p[i] = i;
    for (int i = 0; i < n; i++) if (eq[i][1] == '=') p[find(eq[i][0] - 'a')] = find(eq[i][3] - 'a');
    for (int i = 0; i < n; i++) if (eq[i][1] == '!' && find(eq[i][0] - 'a') == find(eq[i][3] - 'a')) return 0;
    return 1;
}

int main(void)
{
    char a[][5] = {"a==b", "b!=a"}, b[][5] = {"a==b", "b==c", "a==c"}, c[][5] = {"a==b", "b!=c", "c==a"}, d[][5] = {"a!=a"};
    assert(!satisfiable(a, 2) && satisfiable(b, 3) && !satisfiable(c, 3) && !satisfiable(d, 1));
    char e[12][5];
    for (int it = 0; it < 3000; it++) {
        int n = rnd(1, 10), vars = 5;
        for (int i = 0; i < n; i++) { e[i][0] = (char)('a' + rnd(0, vars - 1)); e[i][1] = rnd(0, 1) ? '=' : '!'; e[i][2] = '='; e[i][3] = (char)('a' + rnd(0, vars - 1)); e[i][4] = '\0'; }
        int want = 0, val[5];
        for (int code = 0; code < 3125 && !want; code++) {   /* 5 values for each of 5 variables is enough */
            int x = code;
            for (int v = 0; v < vars; v++) { val[v] = x % 5; x /= 5; }
            int ok = 1;
            for (int i = 0; i < n && ok; i++) { int l = val[e[i][0] - 'a'], r = val[e[i][3] - 'a']; ok = e[i][1] == '=' ? l == r : l != r; }
            want = ok;
        }
        assert(satisfiable(e, n) == want);
    }
    printf("p17 OK\n");
    return 0;
}
