/* Problem 17: Single-letter variables par "a==b" aur "b!=c" jaise equations.
 *             Kya SAB ek saath satisfy ho sakte hain?
 *   ["a==b","b!=a"] -> nahi;  ["a==b","b==c","a==c"] -> haan;  ["a==b","b!=c","c==a"] -> nahi
 * Do passes: pehle saare "==" jodiyan unite karo; phir har "!=" jodi
 * ALAG sets mein honi chahiye. (Kram maayne rakhta hai: pehle saari equalities.)
 * Brute force se jaancha: 5 variables ke saath, har ek ko
 * value 0..4 dene ka har tareeka try karo (zaroorat ho to sab 5 ko alag rakhne ke liye 5 values kaafi hain).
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
        for (int code = 0; code < 3125 && !want; code++) {   /* 5 variables mein se har ek ke liye 5 values kaafi hain */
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
